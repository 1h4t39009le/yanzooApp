#pragma once

#include <QString>

#include "EmployeeRole.hpp"
#include "Ids.hpp"

// Данные сотрудника как записи БД (не идентичность текущей сессии).
struct Employee {
    EmployeeId id{};
    QString fullName;
    EmployeeRole role{EmployeeRole::Keeper};
};
