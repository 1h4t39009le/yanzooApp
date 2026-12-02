#include "SqlVetRepo.hpp"
#include <QVariant>
#include <utility>
#include "Core/Sql/Repo/SqlHelpers.hpp"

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
        events.append({
            MedEventId{q->value("event_id").toULongLong()},
            AnimalId{q->value("animal_id").toULongLong()},
            q->value("date").toDate(),
            parseMedEventType(q->value("type").toString()).value_or(MedEventType::CheckUp),
            q->value("nickname").toString(),
            q->value("species").toString(),
            q->value("age").toInt()
        });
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

    emit medEventLoaded(reqId, MedEvent{
        MedEventId{q->value("event_id").toULongLong()},
        AnimalId{q->value("animal_id").toULongLong()},
        q->value("date").toDate(),
        parseMedEventType(q->value("type").toString()).value_or(MedEventType::CheckUp),
        q->value("nickname").toString(),
        q->value("species").toString(),
        q->value("age").toInt()
    });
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

    emit animalLoaded(reqId, Animal{
        AnimalId{q->value("animal_id").toULongLong()},
        EnclosureId{q->value("enclosure_id").toULongLong()},
        RationId{q->value("ration_id").toULongLong()},
        q->value("species").toString(),
        q->value("nickname").toString(),
        q->value("gender").toString(),
        q->value("age").toInt(),
        q->value("hours_since_fed").isNull() ? 0 : q->value("hours_since_fed").toInt()
    });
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
        history.entries.append({
            q->value("date").toDate(),
            parseMedEventType(q->value("type").toString()).value_or(MedEventType::CheckUp),
            q->value("result").toString()
        });
    }
    emit medHistoryLoaded(reqId, std::move(history));
}

void SqlVetRepo::recordMedEvent(RequestId reqId, MedEventId medEventId, const QString& result)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("UPDATE MedicalEvent SET result = :result WHERE event_id = :id");
    q->bindValue(":result", result);
    q->bindValue(":id", medEventId.value);
    if (!execQuery(this, *q, reqId)) return;

    emit medEventRecorded(reqId);
}
