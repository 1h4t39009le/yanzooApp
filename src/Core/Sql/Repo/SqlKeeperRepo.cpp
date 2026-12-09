#include "SqlKeeperRepo.hpp"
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

Enclosure parseEnclosure(const QSqlQuery& q)
{
    return Enclosure{
        EnclosureId{q.value("enclosure_id").toULongLong()},
        q.value("name").toString(),
        q.value("animal_count").toInt(),
        q.value("max_hours_since_fed").toInt()
    };
}

Ration parseRation(QSqlQuery& q)
{
    Ration ration{
        RationId{q.value("ration_id").toULongLong()},
        q.value("name").toString(),
        q.value("frequency").toString(),
        {}
    };
    do {
        ration.ingredients.append({
            q.value("feed_name").toString(),
            q.value("amount").toInt(),
            q.value("unit").toString()
        });
    } while (q.next());
    return ration;
}

} // namespace

SqlKeeperRepo::SqlKeeperRepo(DbConnection* db, QObject* parent)
    : KeeperRepo(parent), m_db{db}
{
}

void SqlKeeperRepo::requestAssignedEnclosures(RequestId reqId, EmployeeId employeeId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("SELECT e.* FROM UserEnclosureView e "
               "JOIN KeeperToEnclView k ON e.enclosure_id = k.enclosure_id "
               "WHERE k.employee_id = :id ORDER BY e.enclosure_id");
    q->bindValue(":id", employeeId.value);
    if (!execQuery(this, *q, reqId)) return;

    QList<Enclosure> enclosures;
    while (q->next()) {
        enclosures.append(parseEnclosure(*q));
    }
    emit assignedEnclosuresLoaded(reqId, enclosures);
}

void SqlKeeperRepo::requestEnclosure(RequestId reqId, EnclosureId enclosureId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("SELECT * FROM UserEnclosureView WHERE enclosure_id = :id");
    q->bindValue(":id", enclosureId.value);
    if (!execQuery(this, *q, reqId)) return;

    if (!q->next()) {
        emit enclosureLoaded(reqId, std::nullopt);
        return;
    }

    emit enclosureLoaded(reqId, parseEnclosure(*q));
}

void SqlKeeperRepo::requestAnimalsInEnclosure(RequestId reqId, EnclosureId enclosureId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("SELECT * FROM UserAnimView WHERE enclosure_id = :id ORDER BY nickname");
    q->bindValue(":id", enclosureId.value);
    if (!execQuery(this, *q, reqId)) return;

    QList<Animal> animals;
    while (q->next()) {
        animals.append(parseAnimal(*q));
    }
    emit animalsInEnclosureLoaded(reqId, enclosureId, animals);
}

void SqlKeeperRepo::requestAnimal(RequestId reqId, AnimalId animalId)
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

void SqlKeeperRepo::requestRation(RequestId reqId, RationId rationId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("SELECT * FROM UserRationView WHERE ration_id = :id "
               "ORDER BY ration_detail_id");
    q->bindValue(":id", rationId.value);
    if (!execQuery(this, *q, reqId)) return;

    if (!q->next()) {
        emit rationLoaded(reqId, std::nullopt);
        return;
    }

    emit rationLoaded(reqId, parseRation(*q));
}

void SqlKeeperRepo::registerFeeding(RequestId reqId, EmployeeId employeeId,
                                    AnimalId animalId, const QString& notes)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    // ODBC: OUTPUT-параметры передаются через escape-синтаксис {call ...}.
    q->prepare("{call dbo.KeeperRegisterFeeding (:employee_id, :animal_id, "
               ":note, :errc)}");
    const QString note = notes.trimmed();
    q->bindValue(":animal_id", animalId.value);
    q->bindValue(":employee_id", employeeId.value);
    q->bindValue(":note", note);
    q->bindValue(":errc", 0, QSql::Out);
    if (!execQuery(this, *q, reqId)) return;

    if (emitCommandError(this, reqId, *q, {
            SqlKeeperRepo::tr("Employee was not found."),
            SqlKeeperRepo::tr("Animal was not found.")
        })) {
        return;
    }

    emit feedingRegistered(reqId);
}
