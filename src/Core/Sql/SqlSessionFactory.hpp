#pragma once
#include "Core/Session/SessionFactory.hpp"

class DbConnection;

class SqlSessionFactory : public SessionFactory {
public:
    explicit SqlSessionFactory(DbConnection* db);

	EmployeeSession* createSession(LocalEmployee employee, QObject* parent = nullptr) override;

private:
    DbConnection* m_db;
};
