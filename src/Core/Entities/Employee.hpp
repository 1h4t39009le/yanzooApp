#pragma once
#include "Ids.hpp"
#include "EmployeeRole.hpp"

class Employee {
public:
    EmployeeId id() const { return m_id; }
    EmployeeRole role() const { return m_role; }

    // Фабрика для репозиториев: список доступных ветеринаров.
    static Employee vet(EmployeeId id) { return Employee(id, EmployeeRole::Vet); }

private:
    explicit Employee(EmployeeId id, EmployeeRole role)
        : m_id(id)
        , m_role(role)
    {}

    EmployeeId m_id;
    EmployeeRole m_role;
    friend class AuthSession;
};
