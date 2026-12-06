#include "SqlZootechRepo.hpp"

#include <QDate>
#include <QDateTime>

namespace {

QList<Enclosure> fakeEnclosures()
{
    return {{EnclosureId{1}, QStringLiteral("Вольер 1"), 2, 5},
            {EnclosureId{2}, QStringLiteral("Аквариум 2"), 1, 12}};
}

QList<Animal> fakeAnimals()
{
    return {{AnimalId{1}, EnclosureId{1}, RationId{1},
             QStringLiteral("Лев"), QStringLiteral("Симба"),
             QStringLiteral("Самец"), 4, 3},
            {AnimalId{2}, EnclosureId{2}, RationId{2},
             QStringLiteral("Пингвин"), QStringLiteral("Пингвин"),
             QStringLiteral("Самка"), 2, 7}};
}

QList<Ration> fakeRations()
{
    return {{RationId{1}, QStringLiteral("Мясной"), QStringLiteral("2 раза в день"),
             {{QStringLiteral("Мясо"), 2, QStringLiteral("кг")}}},
            {RationId{2}, QStringLiteral("Рыбный"), QStringLiteral("3 раза в день"),
             {{QStringLiteral("Рыба"), 1, QStringLiteral("кг")}}}};
}

} // namespace

SqlZootechRepo::SqlZootechRepo(DbConnection* db, QObject* parent)
    : ZootechRepo(parent)
    , m_db{db}
{}

void SqlZootechRepo::requestAvailableEnclosures(RequestId reqId)
{
    emit availableEnclosuresLoaded(reqId, fakeEnclosures());
}

void SqlZootechRepo::requestAvailableAnimals(RequestId reqId)
{
    emit availableAnimalsLoaded(reqId, fakeAnimals());
}

void SqlZootechRepo::requestAvailableRations(RequestId reqId)
{
    emit availableRationsLoaded(reqId, fakeRations());
}

void SqlZootechRepo::requestAssignedEnclosures(RequestId reqId, EmployeeId)
{
    emit assignedEnclosuresLoaded(reqId, fakeEnclosures());
}

void SqlZootechRepo::requestEnclosure(RequestId reqId, EnclosureId enclosureId)
{
    for (const Enclosure& enclosure : fakeEnclosures()) {
        if (enclosure.id == enclosureId) {
            emit enclosureLoaded(reqId, enclosure);
            return;
        }
    }
    emit enclosureLoaded(reqId, std::nullopt);
}

void SqlZootechRepo::requestAnimalsInEnclosure(RequestId reqId, EnclosureId enclosureId)
{
    QList<Animal> result;
    for (const Animal& animal : fakeAnimals()) {
        if (animal.enclosureId == enclosureId) {
            result.append(animal);
        }
    }
    emit enclosureAnimalsLoaded(reqId, enclosureId, result);
}

void SqlZootechRepo::requestAnimal(RequestId reqId, AnimalId animalId)
{
    for (const Animal& animal : fakeAnimals()) {
        if (animal.id == animalId) {
            emit animalLoaded(reqId, animal);
            return;
        }
    }
    emit animalLoaded(reqId, std::nullopt);
}

void SqlZootechRepo::requestRation(RequestId reqId, RationId rationId)
{
    for (const Ration& ration : fakeRations()) {
        if (ration.id == rationId) {
            emit rationLoaded(reqId, ration);
            return;
        }
    }
    emit rationLoaded(reqId, std::nullopt);
}

void SqlZootechRepo::requestFeedingHistory(RequestId reqId, AnimalId animalId)
{
    FeedingHistory history;
    history.entries.append({animalId, QDateTime::currentDateTime(),
                            QStringLiteral("Тестовая запись кормления")});
    emit feedingHistoryLoaded(reqId, history);
}

void SqlZootechRepo::requestAvailableVets(RequestId reqId)
{
    emit availableVetsLoaded(reqId, {});
}

void SqlZootechRepo::registerAdmission(RequestId reqId,
                                        EmployeeId,
                                        const QString&,
                                        const QString&,
                                        const QString&,
                                        const QDate&,
                                        EnclosureId,
                                        RationId,
                                        const QDate&)
{
    emit admissionRegistered(reqId);
}

void SqlZootechRepo::registerMovement(RequestId reqId,
                                       EmployeeId,
                                       AnimalId,
                                       EnclosureId,
                                       EnclosureId,
                                       const QDateTime&)
{
    emit movementRegistered(reqId);
}

void SqlZootechRepo::registerExit(RequestId reqId, AnimalId, const QDate&)
{
    emit exitRegistered(reqId);
}

void SqlZootechRepo::registerEnclosure(RequestId reqId,
                                        const QString&,
                                        const QString&,
                                        int)
{
    emit enclosureRegistered(reqId);
}

void SqlZootechRepo::registerRation(RequestId reqId,
                                     const QString&,
                                     const QString&,
                                     const QList<RationIngredient>&)
{
    emit rationRegistered(reqId);
}

void SqlZootechRepo::updateAnimalRation(RequestId reqId, AnimalId, RationId)
{
    emit animalRationUpdated(reqId);
}

void SqlZootechRepo::assignAnimalMedEvent(RequestId reqId,
                                           EmployeeId,
                                           AnimalId,
                                           MedEventType,
                                           const QDateTime&)
{
    emit animalMedEventAssigned(reqId);
}
