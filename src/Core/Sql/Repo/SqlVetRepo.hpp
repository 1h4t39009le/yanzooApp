#pragma once
#include "Core/Repo/VetRepo.hpp"

class DbConnection;

class SqlVetRepo : public VetRepo {
    Q_OBJECT
public:
    explicit SqlVetRepo(DbConnection* db, QObject* parent = nullptr);

public slots:
	virtual void requestAssignedMedEvents(RequestId reqId, EmployeeId employeeId) override;
    virtual void requestMedEvent(RequestId reqId, MedEventId medEventId) override;
    virtual void requestAnimal(RequestId reqId, AnimalId animalId) override;
	virtual void requestMedHistory(RequestId reqId, AnimalId animalId) override;
    virtual void recordMedEvent(RequestId reqId, MedEventId medEventId, const QString& result) override;

private:
    DbConnection* m_db;
};