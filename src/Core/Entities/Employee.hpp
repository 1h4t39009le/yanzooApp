#pragma once

#include <QString>

#include "EmployeeRole.hpp"
#include "Ids.hpp"

// Данные сотрудника как записи БД (не идентичность текущей сессии).
struct Employee {
    EmployeeId id{};
    QString firstName;
    QString lastName;
    EmployeeRole role{EmployeeRole::Keeper};

    QString fullName() const
    {
        return QStringLiteral("%1 %2").arg(firstName, lastName).trimmed();
    }
};
