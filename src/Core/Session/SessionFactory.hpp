#pragma once
#include <QObject>
#include "Core/Entities/Employee.hpp"

class EmployeeSession;

class SessionFactory {
public:
    virtual ~SessionFactory() = default;
    virtual EmployeeSession* createSession(Employee employee, QObject* parent = nullptr) = 0;
};
