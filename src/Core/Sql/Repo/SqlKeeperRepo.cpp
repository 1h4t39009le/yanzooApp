#include "SqlKeeperRepo.hpp"
#include <QVariant>
#include <utility>
#include "Core/Sql/Repo/SqlHelpers.hpp"

using namespace Qt::StringLiterals;

namespace {

Animal mapAnimalRow(const QSqlQuery& query)
{
    Animal animal;
    animal.id            = AnimalId{ query.value(0).toULongLong() };
    animal.enclosureId   = EnclosureId{ query.value(1).toULongLong() };
    animal.rationId      = RationId{ query.value(2).toULongLong() };
    animal.species       = query.value(3).toString();
    animal.nickname      = query.value(4).toString();
    animal.gender        = query.value(5).toString();
    animal.age           = query.value(6).toInt();
    animal.hoursSinceFed = query.value(7).isNull() ? 0 : query.value(7).toInt();
    return animal;
}

} // namespace

SqlKeeperRepo::SqlKeeperRepo(DbConnection* db, QObject* parent)
    : KeeperRepo(parent)
    , m_db{db}
{
}

void SqlKeeperRepo::requestAssignedEnclosures(RequestId reqId, EmployeeId employeeId)
{
    auto query = openQuery(this, m_db, reqId);
    if (!query) {
        return;
    }

    query->prepare(
        "SELECT e.enclosure_id, e.name, e.animal_count, e.max_hours_since_fed "
        "FROM UserEnclosureView e "
        "JOIN KeeperToEnclView k ON e.enclosure_id = k.enclosure_id "
        "WHERE k.employee_id = :employee_id "
        "ORDER BY e.enclosure_id"_L1
    );
    query->bindValue(":employee_id"_L1, static_cast<qulonglong>(employeeId.value));

    if (!execQuery(this, *query, reqId)) {
        return;
    }

    QList<Enclosure> enclosures;
    while (query->next()) {
        Enclosure enc;
        enc.id               = EnclosureId{ query->value(0).toULongLong() };
        enc.name             = query->value(1).toString();
        enc.animalCount      = query->value(2).toInt();
        enc.maxHoursSinceFed = query->value(3).isNull() ? 0 : query->value(3).toInt();
        enclosures.append(std::move(enc));
    }

    emit assignedEnclosuresLoaded(reqId, enclosures);
}

void SqlKeeperRepo::requestEnclosure(RequestId reqId, EnclosureId enclosureId)
{
    auto query = openQuery(this, m_db, reqId);
    if (!query) {
        return;
    }

    query->prepare(
        "SELECT enclosure_id, name, animal_count, max_hours_since_fed "
        "FROM UserEnclosureView "
        "WHERE enclosure_id = :enclosure_id"_L1
    );
    query->bindValue(":enclosure_id"_L1, static_cast<qulonglong>(enclosureId.value));

    if (!execQuery(this, *query, reqId)) {
        return;
    }

    if (!query->next()) {
        emit enclosureLoaded(reqId, std::nullopt);
        return;
    }

    Enclosure enc;
    enc.id               = EnclosureId{ query->value(0).toULongLong() };
    enc.name             = query->value(1).toString();
    enc.animalCount      = query->value(2).toInt();
    enc.maxHoursSinceFed = query->value(3).isNull() ? 0 : query->value(3).toInt();

    emit enclosureLoaded(reqId, std::move(enc));
}

void SqlKeeperRepo::requestAnimalsInEnclosure(RequestId reqId, EnclosureId enclosureId)
{
    auto query = openQuery(this, m_db, reqId);
    if (!query) {
        return;
    }

    query->prepare(
        "SELECT animal_id, enclosure_id, ration_id, species, nickname, gender, age, hours_since_fed "
        "FROM UserAnimView "
        "WHERE enclosure_id = :enclosure_id "
        "ORDER BY nickname"_L1
    );
    query->bindValue(":enclosure_id"_L1, static_cast<qulonglong>(enclosureId.value));

    if (!execQuery(this, *query, reqId)) {
        return;
    }

    QList<Animal> animals;
    while (query->next()) {
        animals.append(mapAnimalRow(*query));
    }

    emit animalsInEnclosureLoaded(reqId, enclosureId, animals);
}

void SqlKeeperRepo::requestAnimal(RequestId reqId, AnimalId animalId)
{
    auto query = openQuery(this, m_db, reqId);
    if (!query) {
        return;
    }

    query->prepare(
        "SELECT animal_id, enclosure_id, ration_id, species, nickname, gender, age, hours_since_fed "
        "FROM UserAnimView "
        "WHERE animal_id = :animal_id"_L1
    );
    query->bindValue(":animal_id"_L1, static_cast<qulonglong>(animalId.value));

    if (!execQuery(this, *query, reqId)) {
        return;
    }

    if (!query->next()) {
        emit animalLoaded(reqId, std::nullopt);
        return;
    }

    emit animalLoaded(reqId, mapAnimalRow(*query));
}

void SqlKeeperRepo::requestRation(RequestId reqId, RationId rationId)
{
    auto query = openQuery(this, m_db, reqId);
    if (!query) {
        return;
    }

    query->prepare(
        "SELECT ration_id, name, frequency, feed_name, amount, unit "
        "FROM UserRationView "
        "WHERE ration_id = :ration_id "
        "ORDER BY ration_detail_id"_L1
    );
    query->bindValue(":ration_id"_L1, static_cast<qulonglong>(rationId.value));

    if (!execQuery(this, *query, reqId)) {
        return;
    }

    if (!query->next()) {
        emit rationLoaded(reqId, std::nullopt);
        return;
    }

    Ration ration;
    ration.id        = RationId{ query->value(0).toULongLong() };
    ration.name      = query->value(1).toString();
    ration.frequency = query->value(2).toString();

    do {
        RationIngredient item;
        item.name   = query->value(3).toString();
        item.amount = query->value(4).toInt();
        item.unit   = query->value(5).toString();
        ration.ingredients.append(std::move(item));
    } while (query->next());

    emit rationLoaded(reqId, std::move(ration));
}

void SqlKeeperRepo::registerFeeding(RequestId reqId, EmployeeId employeeId, AnimalId animalId, const QString& notes)
{
    auto query = openQuery(this, m_db, reqId);
    if (!query) {
        return;
    }

    query->prepare(
        "INSERT INTO Feeding (animal_id, employee_id, date, note) "
        "VALUES (:animal_id, :employee_id, GETDATE(), :note)"_L1
    );
    query->bindValue(":animal_id"_L1, static_cast<qulonglong>(animalId.value));
    query->bindValue(":employee_id"_L1, static_cast<qulonglong>(employeeId.value));

    const QString trimmedNote = notes.trimmed();
    // v1: типизированный NULL — обычный QVariant() ODBC может не принять как параметр.
    query->bindValue(":note"_L1, trimmedNote.isEmpty()
                                      ? QVariant(QMetaType(QMetaType::QString))
                                      : QVariant(trimmedNote));

    if (!execQuery(this, *query, reqId)) {
        return;
    }

    emit feedingRegistered(reqId);
}
