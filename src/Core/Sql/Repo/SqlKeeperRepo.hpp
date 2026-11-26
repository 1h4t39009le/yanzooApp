#pragma once
#include "Core/Repo/KeeperRepo.hpp"

class DbConnection;

class SqlKeeperRepo : public KeeperRepo {
    Q_OBJECT
public:
    explicit SqlKeeperRepo(DbConnection* db, QObject* parent = nullptr);

public slots:
    void requestAssignedEnclosures(RequestId reqId, EmployeeId employeeId) override;
    void requestEnclosure(RequestId reqId, EnclosureId enclosureId) override;
    void requestAnimalsInEnclosure(RequestId reqId, EnclosureId enclosureId) override;
    void requestAnimal(RequestId reqId, AnimalId animalId) override;
    void requestRation(RequestId reqId, RationId rationId) override;
    void registerFeeding(RequestId reqId, EmployeeId employeeId, AnimalId animalId, const QString& notes) override;

private:
    DbConnection* m_db;
};
