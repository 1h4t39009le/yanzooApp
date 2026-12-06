#pragma once

#include <QDate>
#include <QDateTime>
#include <QList>
#include <QString>
#include <optional>

#include "Core/Entities/Animal.hpp"
#include "Core/Entities/Employee.hpp"
#include "Core/Entities/Enclosure.hpp"
#include "Core/Entities/FeedingHistory.hpp"
#include "Core/Entities/Ids.hpp"
#include "Core/Entities/MedEventType.hpp"
#include "Core/Entities/Ration.hpp"
#include "Repo.hpp"

class ZootechRepo : public Repo {
    Q_OBJECT
public:
    ~ZootechRepo() override = default;

public slots:
    virtual void requestAvailableEnclosures(RequestId reqId) = 0;
    virtual void requestAvailableAnimals(RequestId reqId) = 0;
    virtual void requestAvailableRations(RequestId reqId) = 0;
    virtual void requestAssignedEnclosures(RequestId reqId, EmployeeId employeeId) = 0;
    virtual void requestEnclosure(RequestId reqId, EnclosureId enclosureId) = 0;
    virtual void requestAnimalsInEnclosure(RequestId reqId, EnclosureId enclosureId) = 0;
    virtual void requestAnimal(RequestId reqId, AnimalId animalId) = 0;
    virtual void requestRation(RequestId reqId, RationId rationId) = 0;
    virtual void requestFeedingHistory(RequestId reqId, AnimalId animalId) = 0;
    virtual void requestAvailableVets(RequestId reqId) = 0;

    virtual void registerAdmission(RequestId reqId,
                                    EmployeeId employeeId,
                                    const QString& nickname,
                                    const QString& species,
                                    const QString& gender,
                                    const QDate& birthDate,
                                    EnclosureId enclosureId,
                                    RationId rationId,
                                    const QDate& admissionDate) = 0;
    virtual void registerMovement(RequestId reqId,
                                   EmployeeId employeeId,
                                   AnimalId animalId,
                                   EnclosureId fromEnclosureId,
                                   EnclosureId toEnclosureId,
                                   const QDateTime& date) = 0;
    virtual void registerExit(RequestId reqId, AnimalId animalId, const QDate& exitDate) = 0;
    virtual void registerEnclosure(RequestId reqId,
                                    const QString& name,
                                    const QString& type,
                                    int capacity) = 0;
    virtual void registerRation(RequestId reqId,
                                 const QString& name,
                                 const QString& frequency,
                                 const QList<RationIngredient>& ingredients) = 0;
    virtual void updateAnimalRation(RequestId reqId, AnimalId animalId, RationId rationId) = 0;
    virtual void assignAnimalMedEvent(RequestId reqId,
                                       EmployeeId vetId,
                                       AnimalId animalId,
                                       MedEventType type,
                                       const QDateTime& date) = 0;

signals:
    void availableEnclosuresLoaded(RequestId reqId, const QList<Enclosure>& enclosures);
    void availableAnimalsLoaded(RequestId reqId, const QList<Animal>& animals);
    void availableRationsLoaded(RequestId reqId, const QList<Ration>& rations);
    void assignedEnclosuresLoaded(RequestId reqId, const QList<Enclosure>& enclosures);
    void enclosureLoaded(RequestId reqId, std::optional<Enclosure> enclosure);
    void enclosureAnimalsLoaded(RequestId reqId, EnclosureId enclosureId, const QList<Animal>& animals);
    void animalLoaded(RequestId reqId, std::optional<Animal> animal);
    void rationLoaded(RequestId reqId, std::optional<Ration> ration);
    void feedingHistoryLoaded(RequestId reqId, const FeedingHistory& history);
    void availableVetsLoaded(RequestId reqId, const QList<Employee>& vets);

    void admissionRegistered(RequestId reqId);
    void movementRegistered(RequestId reqId);
    void exitRegistered(RequestId reqId);
    void enclosureRegistered(RequestId reqId);
    void rationRegistered(RequestId reqId);
    void animalRationUpdated(RequestId reqId);
    void animalMedEventAssigned(RequestId reqId);

protected:
    explicit ZootechRepo(QObject* parent = nullptr) : Repo(parent) {}
};
