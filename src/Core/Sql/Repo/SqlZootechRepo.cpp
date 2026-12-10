#include "SqlZootechRepo.hpp"

#include "Core/Entities/Employee.hpp"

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
        q.value("max_hours_since_fed").toInt(),
        q.value("capacity").toInt()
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

FeedingEntry parseFeedingEntry(const QSqlQuery& q)
{
    return FeedingEntry{
        AnimalId{q.value("animal_id").toULongLong()},
        q.value("date").toDateTime(),
        q.value("note").toString()
    };
}

QString medEventTypeDbName(MedEventType type)
{
    switch (type) {
    case MedEventType::CheckUp:
        return QStringLiteral("Осмотр");
    case MedEventType::Vaccination:
        return QStringLiteral("Вакцинация");
    case MedEventType::Treatment:
        return QStringLiteral("Лечение");
    }
    return {};
}

Employee parseEmployee(const QSqlQuery& q)
{
    const QString fullName = q.value("full_name").toString().trimmed();
    const int space = fullName.indexOf(' ');

    return Employee{
        EmployeeId{q.value("employee_id").toULongLong()},
        space < 0 ? fullName : fullName.left(space),
        space < 0 ? QString() : fullName.mid(space + 1).trimmed(),
        EmployeeRole::Vet
    };
}

} // namespace

SqlZootechRepo::SqlZootechRepo(DbConnection* db, QObject* parent)
    : ZootechRepo(parent)
    , m_db{db}
{}

void SqlZootechRepo::requestAvailableEnclosures(RequestId reqId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    // ActiveEnclosure не содержит счётчиков — добавляем их пустыми, чтобы
    // parseEnclosure не ругался на отсутствующие поля.
    q->prepare("SELECT enclosure_id, name, capacity, 0 AS animal_count, "
               "0 AS max_hours_since_fed FROM ActiveEnclosure ORDER BY name");
    if (!execQuery(this, *q, reqId)) return;

    QList<Enclosure> enclosures;
    while (q->next()) {
        enclosures.append(parseEnclosure(*q));
    }
    emit availableEnclosuresLoaded(reqId, enclosures);
}

void SqlZootechRepo::requestAvailableRations(RequestId reqId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    // Каталог для форм: ингредиенты здесь не нужны.
    q->prepare("SELECT DISTINCT ration_id, name, frequency FROM UserRationView "
               "ORDER BY name");
    if (!execQuery(this, *q, reqId)) return;

    QList<Ration> rations;
    while (q->next()) {
        rations.append(Ration{
            RationId{q->value("ration_id").toULongLong()},
            q->value("name").toString(),
            q->value("frequency").toString(),
            {}
        });
    }
    emit availableRationsLoaded(reqId, rations);
}

void SqlZootechRepo::requestAvailableVets(RequestId reqId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    // Кириллица в исходнике в UTF-8 (/utf-8), N'...' — SQL-литерал NVARCHAR.
    q->prepare("SELECT employee_id, full_name FROM ActiveEmployee "
               "WHERE position = N'Ветеринарный врач' ORDER BY full_name");
    if (!execQuery(this, *q, reqId)) return;

    QList<Employee> vets;
    while (q->next()) {
        vets.append(parseEmployee(*q));
    }
    emit availableVetsLoaded(reqId, vets);
}

void SqlZootechRepo::requestAssignedEnclosures(RequestId reqId, EmployeeId employeeId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("SELECT e.* FROM UserEnclosureView e "
               "JOIN ZootechToEnclView z ON e.enclosure_id = z.enclosure_id "
               "WHERE z.employee_id = :id ORDER BY e.enclosure_id");
    q->bindValue(":id", employeeId.value);
    if (!execQuery(this, *q, reqId)) return;

    QList<Enclosure> enclosures;
    while (q->next()) {
        enclosures.append(parseEnclosure(*q));
    }
    emit assignedEnclosuresLoaded(reqId, enclosures);
}

void SqlZootechRepo::requestEnclosure(RequestId reqId, EnclosureId enclosureId)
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

void SqlZootechRepo::requestAnimalsInEnclosure(RequestId reqId, EnclosureId enclosureId)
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
    emit enclosureAnimalsLoaded(reqId, enclosureId, animals);
}

void SqlZootechRepo::requestAnimal(RequestId reqId, AnimalId animalId)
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

void SqlZootechRepo::requestRation(RequestId reqId, RationId rationId)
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

void SqlZootechRepo::requestFeedingHistory(RequestId reqId, AnimalId animalId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("SELECT * FROM Feeding WHERE animal_id = :id ORDER BY date DESC");
    q->bindValue(":id", animalId.value);
    if (!execQuery(this, *q, reqId)) return;

    FeedingHistory history;
    while (q->next()) {
        history.entries.append(parseFeedingEntry(*q));
    }
    emit feedingHistoryLoaded(reqId, history);
}

void SqlZootechRepo::registerAdmission(RequestId reqId,
                                        EmployeeId,
                                        const QString& nickname,
                                        const QString& species,
                                        const QString& gender,
                                        const QDate& birthDate,
                                        EnclosureId enclosureId,
                                        RationId rationId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    // Дата поступления задаётся процедурой через GETDATE().
    q->prepare("{call dbo.ZootechRegisterAdmission (:nickname, :species, :gender, "
               ":birth_date, :enclosure_id, :ration_id)}");
    q->bindValue(":nickname", nickname);
    q->bindValue(":species", species);
    q->bindValue(":gender", gender);
    q->bindValue(":birth_date", birthDate);
    q->bindValue(":enclosure_id", enclosureId.value);
    q->bindValue(":ration_id", rationId.value);
    if (!execQuery(this, *q, reqId)) return;

    emit admissionRegistered(reqId);
}

void SqlZootechRepo::registerMovement(RequestId reqId,
                                       EmployeeId employeeId,
                                       AnimalId animalId,
                                       EnclosureId toEnclosureId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    // Вольер «откуда» и дата определяет процедура.
    q->prepare("{call dbo.ZootechRegisterMovement (:employee_id, :animal_id, "
               ":to_enclosure_id, :errc)}");
    q->bindValue(":employee_id", employeeId.value);
    q->bindValue(":animal_id", animalId.value);
    q->bindValue(":to_enclosure_id", toEnclosureId.value);
    q->bindValue(":errc", 0, QSql::Out);
    if (!execQuery(this, *q, reqId)) return;

    if (emitCommandError(this, reqId, *q, {
            SqlZootechRepo::tr("Employee was not found."),
            SqlZootechRepo::tr("Animal was not found."),
            SqlZootechRepo::tr("Enclosure was not found."),
            SqlZootechRepo::tr("Movement failed: destination may be full or the same as source.")
        })) {
        return;
    }

    emit movementRegistered(reqId);
}

void SqlZootechRepo::registerExit(RequestId reqId, AnimalId animalId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("{call dbo.ZootechRegisterExit (:animal_id, :errc)}");
    q->bindValue(":animal_id", animalId.value);
    q->bindValue(":errc", 0, QSql::Out);
    if (!execQuery(this, *q, reqId)) return;

    if (emitCommandError(this, reqId, *q, {
            SqlZootechRepo::tr("Animal was not found."),
            SqlZootechRepo::tr("Animal has already left.")
        })) {
        return;
    }

    emit exitRegistered(reqId);
}

void SqlZootechRepo::registerEnclosure(RequestId reqId,
                                        const QString& name,
                                        const QString& type,
                                        int capacity)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("{call dbo.ZootechRegisterEnclosure (:name, :type, :capacity, "
               ":errc)}");
    q->bindValue(":name", name);
    q->bindValue(":type", type);
    q->bindValue(":capacity", capacity);
    q->bindValue(":errc", 0, QSql::Out);
    if (!execQuery(this, *q, reqId)) return;

    if (emitCommandError(this, reqId, *q, {
            SqlZootechRepo::tr("Enclosure with this name already exists.")
        })) {
        return;
    }

    emit enclosureRegistered(reqId);
}

void SqlZootechRepo::registerRation(RequestId reqId,
                                     const QString& name,
                                     const QString& frequency,
                                     const QList<RationIngredient>& ingredients)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("{call dbo.ZootechRegisterRation (:name, :frequency, :ration_id)}");
    q->bindValue(":name", name);
    q->bindValue(":frequency", frequency);
    q->bindValue(":ration_id", 0, QSql::Out);
    if (!execQuery(this, *q, reqId)) return;

    const int rationId = q->boundValue(":ration_id").toInt();

    for (const RationIngredient& item : ingredients) {
        q->prepare("{call dbo.ZootechRegisterRationDetail (:ration_id, :feed_name, "
                   ":amount, :unit, :errc)}");
        q->bindValue(":ration_id", rationId);
        q->bindValue(":feed_name", item.name);
        q->bindValue(":amount", item.amount);
        q->bindValue(":unit", item.unit);
        q->bindValue(":errc", 0, QSql::Out);
        if (!execQuery(this, *q, reqId)) return;

        if (emitCommandError(this, reqId, *q, {
                SqlZootechRepo::tr("Ration was not found.")
            })) {
            return;
        }
    }

    emit rationRegistered(reqId);
}

void SqlZootechRepo::updateAnimalRation(RequestId reqId,
                                         AnimalId animalId,
                                         RationId rationId)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("{call dbo.ZootechUpdateAnimalRation (:animal_id, :ration_id, "
               ":errc)}");
    q->bindValue(":animal_id", animalId.value);
    q->bindValue(":ration_id", rationId.value);
    q->bindValue(":errc", 0, QSql::Out);
    if (!execQuery(this, *q, reqId)) return;

    if (emitCommandError(this, reqId, *q, {
            SqlZootechRepo::tr("Animal was not found."),
            SqlZootechRepo::tr("Ration was not found.")
        })) {
        return;
    }

    emit animalRationUpdated(reqId);
}

void SqlZootechRepo::assignAnimalMedEvent(RequestId reqId,
                                           EmployeeId vetId,
                                           AnimalId animalId,
                                           MedEventType type,
                                           const QDateTime& date)
{
    auto q = openQuery(this, m_db, reqId);
    if (!q) return;

    q->prepare("{call dbo.ZootechAssignMedEvent (:employee_id, :animal_id, :type, "
               ":date, :errc)}");
    q->bindValue(":employee_id", vetId.value);
    q->bindValue(":animal_id", animalId.value);
    q->bindValue(":type", medEventTypeDbName(type));
    q->bindValue(":date", date);
    q->bindValue(":errc", 0, QSql::Out);
    if (!execQuery(this, *q, reqId)) return;

    if (emitCommandError(this, reqId, *q, {
            SqlZootechRepo::tr("Animal was not found."),
            SqlZootechRepo::tr("Employee was not found.")
        })) {
        return;
    }

    emit animalMedEventAssigned(reqId);
}
