#pragma once

#include "Core/Repo/ZootechRepo.hpp"

class DbConnection;

class SqlZootechRepo : public ZootechRepo {
    Q_OBJECT
public:
    explicit SqlZootechRepo(DbConnection* db, QObject* parent = nullptr);

    void requestAvailableEnclosures(RequestId reqId) override;
    void requestAvailableRations(RequestId reqId) override;
    void requestAssignedEnclosures(RequestId reqId, EmployeeId employeeId) override;
    void requestEnclosure(RequestId reqId, EnclosureId enclosureId) override;
    void requestAnimalsInEnclosure(RequestId reqId, EnclosureId enclosureId) override;
    void requestAnimal(RequestId reqId, AnimalId animalId) override;
    void requestRation(RequestId reqId, RationId rationId) override;
    void requestFeedingHistory(RequestId reqId, AnimalId animalId) override;
    void requestAvailableVets(RequestId reqId) override;

    void registerAdmission(RequestId reqId,
                            EmployeeId employeeId,
                            const QString& nickname,
                            const QString& species,
                            const QString& gender,
                            const QDate& birthDate,
                            EnclosureId enclosureId,
                            RationId rationId) override;
    void registerMovement(RequestId reqId,
                           EmployeeId employeeId,
                           AnimalId animalId,
                           EnclosureId toEnclosureId) override;
    void registerExit(RequestId reqId, AnimalId animalId) override;
    void registerEnclosure(RequestId reqId,
                            const QString& name,
                            const QString& type,
                            int capacity) override;
    void registerRation(RequestId reqId,
                         const QString& name,
                         const QString& frequency,
                         const QList<RationIngredient>& ingredients) override;
    void updateAnimalRation(RequestId reqId, AnimalId animalId, RationId rationId) override;
    void assignAnimalMedEvent(RequestId reqId,
                               EmployeeId vetId,
                               AnimalId animalId,
                               MedEventType type,
                               const QDateTime& date) override;

private:
    DbConnection* m_db;
};
