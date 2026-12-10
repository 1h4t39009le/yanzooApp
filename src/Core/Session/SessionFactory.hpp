#pragma once
#include <QObject>
#include "Core/Entities/LocalEmployee.hpp"

class EmployeeSession;

class SessionFactory {
public:
    virtual ~SessionFactory() = default;
    virtual EmployeeSession* createSession(LocalEmployee employee, QObject* parent = nullptr) = 0;
};
