#include "SqlVetRepo.hpp"
#include <QSql>
#include <QVariant>
#include <utility>
#include "Core/Sql/Repo/SqlHelpers.hpp"

namespace {

Animal parseAnimal(const QSqlQuery& q)
{
    return Animal{
        AnimalId{q.value("animal_id").toULongLong()},
        EnclosureId{q.value("enclosure_id").toULongLong()},
        RationId{q.value("ration_id").toULongLong()},
        q.value("species").toString(),
        q.value("nickname").toString(),
        q.value("gender").toString(),
        q.value("age").toInt(),
        q.value("hours_since_fed").isNull() ? 0 : q.value("hours_since_fed").toInt()
    };
}

MedHistoryEntry parseMedHistoryEntry(const QSqlQuery& q)
{
    return MedHistoryEntry{
        q.value("date").toDateTime(),
        parseMedEventType(q.value("type").toString()).value_or(MedEventType::CheckUp),
        q.value("result").toString()
    };
}

std::optional<MedEvent> parseMedEvent(Repo* repo, RequestId reqId, const QSqlQuery& q)
{
    const QString rawType = q.value("type").toString();
    const auto type = parseMedEventType(rawType);
    if (!type) {
        emit repo->errorOccurred(reqId,
            SqlVetRepo::tr("Unknown med event type in database: %1").arg(rawType));
        return std::nullopt;
    }

    return MedEvent{
        MedEventId{q.value("event_id").toULongLong()},
        AnimalId{q.value("animal_id").toULongLong()},
        q.value("date").toDateTime(),
        *type,
        q.value("nickname").toString(),
        q.value("species").toString(),
        q.value("age").toInt()
    };
}

} // namespace

SqlVetRepo::SqlVetRepo(DbConnection* db, QObject* parent)
    : VetRepo(parent), m_db{db}
{
}

void SqlVetRepo::requestAssignedMedEvents(RequestId reqId, EmployeeId employeeId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("SELECT * FROM UserMedEvtView WHERE employee_id = :id "
               "ORDER BY date DESC, event_id DESC");
    q->bindValue(":id", employeeId.value);
    if (!execQuery(this, *q, reqId)) return;

    QList<MedEvent> events;
    while (q->next()) {
        auto event = parseMedEvent(this, reqId, *q);
        if (!event) {
            return;
        }
        events.append(std::move(*event));
    }
    emit assignedMedEventsLoaded(reqId, events);
}

void SqlVetRepo::requestMedEvent(RequestId reqId, MedEventId medEventId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("SELECT * FROM UserMedEvtView WHERE event_id = :id");
    q->bindValue(":id", medEventId.value);
    if (!execQuery(this, *q, reqId)) return;

    if (!q->next()) {
        emit medEventLoaded(reqId, std::nullopt);
        return;
    }
    auto event = parseMedEvent(this, reqId, *q);
    if (!event) {
        return;
    }

    emit medEventLoaded(reqId, std::move(*event));
}

void SqlVetRepo::requestAnimal(RequestId reqId, AnimalId animalId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("SELECT * FROM UserAnimView WHERE animal_id = :id");
    q->bindValue(":id", animalId.value);
    if (!execQuery(this, *q, reqId)) return;

    if (!q->next()) {
        emit animalLoaded(reqId, std::nullopt);
        return;
    }

    emit animalLoaded(reqId, parseAnimal(*q));
}

void SqlVetRepo::requestMedHistory(RequestId reqId, AnimalId animalId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("SELECT * FROM UserMedHistoryView WHERE animal_id = :id "
               "ORDER BY date DESC");
    q->bindValue(":id", animalId.value);
    if (!execQuery(this, *q, reqId)) return;

    MedHistory history;
    while (q->next()) {
        history.entries.append(parseMedHistoryEntry(*q));
    }
    emit medHistoryLoaded(reqId, std::move(history));
}

void SqlVetRepo::recordMedEvent(RequestId reqId, MedEventId medEventId, const QString& result)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("EXEC VetRecordMedEvent :id, :result, :errc OUTPUT");
    q->bindValue(":result", result);
    q->bindValue(":id", medEventId.value);
    q->bindValue(":errc", 0, QSql::Out);
    if (!execQuery(this, *q, reqId)) return;

    if (emitCommandError(this, reqId, *q, {
            SqlVetRepo::tr("Med event was not found.")
        })) {
        return;
    }

    emit medEventRecorded(reqId);
}
