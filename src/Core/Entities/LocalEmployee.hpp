#pragma once

#include "EmployeeRole.hpp"
#include "Ids.hpp"

// Данные текущего вошедшего сотрудника (сессионная идентичность).
class LocalEmployee {
public:
    EmployeeId id() const { return m_id; }
    EmployeeRole role() const { return m_role; }

private:
    explicit LocalEmployee(EmployeeId id, EmployeeRole role)
        : m_id(id)
        , m_role(role)
    {}

    EmployeeId m_id;
    EmployeeRole m_role;

    friend class AuthSession;
};
