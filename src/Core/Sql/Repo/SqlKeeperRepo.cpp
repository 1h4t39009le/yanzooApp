#include "SqlKeeperRepo.hpp"
#include <QVariant>
#include <utility>
#include "Core/Sql/Repo/SqlHelpers.hpp"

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
        enclosures.append({
            EnclosureId{q->value("enclosure_id").toULongLong()},
            q->value("name").toString(),
            q->value("animal_count").toInt(),
            q->value("max_hours_since_fed").isNull() ? 0 : q->value("max_hours_since_fed").toInt()
        });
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

    emit enclosureLoaded(reqId, Enclosure{
        EnclosureId{q->value("enclosure_id").toULongLong()},
        q->value("name").toString(),
        q->value("animal_count").toInt(),
        q->value("max_hours_since_fed").isNull() ? 0 : q->value("max_hours_since_fed").toInt()
    });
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
        animals.append({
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

    Ration ration{
        RationId{q->value("ration_id").toULongLong()},
        q->value("name").toString(),
        q->value("frequency").toString(),
        {}
    };
    do {
        ration.ingredients.append({
            q->value("feed_name").toString(),
            q->value("amount").toInt(),
            q->value("unit").toString()
        });
    } while (q->next());

    emit rationLoaded(reqId, std::move(ration));
}

void SqlKeeperRepo::registerFeeding(RequestId reqId, EmployeeId employeeId,
                                    AnimalId animalId, const QString& notes)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("INSERT INTO Feeding (animal_id, employee_id, date, note) "
               "VALUES (:animal_id, :employee_id, GETDATE(), :note)");
    const QString note = notes.trimmed();
    q->bindValue(":animal_id", animalId.value);
    q->bindValue(":employee_id", employeeId.value);
    q->bindValue(":note", note.isEmpty()
        ? QVariant(QMetaType(QMetaType::QString)) : QVariant(note));
    if (!execQuery(this, *q, reqId)) return;

    emit feedingRegistered(reqId);
}
