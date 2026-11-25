#ifndef ROLEACCESSVIEW_HPP
#define ROLEACCESSVIEW_HPP

#include "DbAccessController.hpp"

#include <QSqlDatabase>
#include <cstdint>

class RoleAccessView : public DbAccessController {
    Q_OBJECT
public:
    using EmployeeID = int64_t;
	struct AnimalInfo {
        int id = 0;
        int enclosureId = 0;
        QString species;
        QString nickname;
        QString gender;
        int age = 0;
        int hoursSinceFed = 0;
        int rationId = 0;
    };

    explicit RoleAccessView(QObject *parent, EmployeeID empId, QSqlDatabase db)
        : DbAccessController(db, parent)
        , m_employeeId(empId)
    {
    }

    EmployeeID employeeId() const { return m_employeeId; }

private:
    EmployeeID m_employeeId;
};

#endif // ROLEACCESSVIEW_HPP
