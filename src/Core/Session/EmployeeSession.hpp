#pragma once
#include <utility>
#include "Core/Entities/LocalEmployee.hpp"
#include "Session.hpp"

class EmployeeSession : public Session {
    Q_OBJECT
public:
    ~EmployeeSession() override = default;

    const LocalEmployee& employee() const { return m_employee; }

public slots:
    void signOut() {
        if (m_signingOut) return;
		m_signingOut = true;
        emit signedOut();
        deleteLater();
    }

signals:
    void signedOut();

protected:
    explicit EmployeeSession(LocalEmployee employee, QObject* parent = nullptr)
        : Session(parent)
        , m_employee{std::move(employee)}
    {}

private:
    LocalEmployee m_employee;
    bool m_signingOut{false};
};
