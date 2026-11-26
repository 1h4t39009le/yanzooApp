#pragma once
#include "Core/Repo/AuthRepo.hpp"

class DbConnection;

class SqlAuthRepo : public AuthRepo {
    Q_OBJECT
public:
    explicit SqlAuthRepo(DbConnection* db, QObject* parent = nullptr);

public slots:
    void searchEmployee(RequestId reqId, const QString& login) override;

private:
    DbConnection* m_db;
};
