#pragma once
#include <utility>
#include "Core/Entities/Employee.hpp"
#include "Session.hpp"

class EmployeeSession : public Session {
    Q_OBJECT
public:
    ~EmployeeSession() override = default;

    const Employee& employee() const { return m_employee; }

public slots:
    void signOut() {
        if (m_signingOut) return;
		m_signingOut = true;
        onSigningOut();
        emit signedOut();
        deleteLater();
    }

signals:
    void signedOut();

protected:
    explicit EmployeeSession(Employee employee, QObject* parent = nullptr)
        : Session(parent)
        , m_employee{std::move(employee)}
    {}

    virtual void onSigningOut() = 0;

private:
    Employee m_employee;
    bool m_signingOut{false};
};
