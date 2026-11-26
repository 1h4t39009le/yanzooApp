#include "SqlAuthRepo.hpp"
#include <QSqlError>
#include <QVariant>
#include "Core/Sql/Repo/SqlHelpers.hpp"

using namespace Qt::StringLiterals;

SqlAuthRepo::SqlAuthRepo(DbConnection* db, QObject* parent)
    : AuthRepo(parent)
    , m_db{db}
{
}

void SqlAuthRepo::searchEmployee(RequestId reqId, const QString& login)
{
    auto query = openQuery(this, m_db, reqId);
    if (!query) {
        return;
    }

    query->prepare(
        "SELECT l.employee_id, e.position "
        "FROM LoginTable l "
        "LEFT JOIN Employee e ON e.employee_id = l.employee_id "
        "AND e.condition = N'Действующий' "
        "WHERE l.login = :login"_L1
    );
    query->bindValue(":login"_L1, login);

    if (!query->exec()) {
        emit errorOccurred(reqId, tr("Authorization error: %1").arg(query->lastError().text()));
        return;
    }

    if (!query->next()) {
        emit searchFinished(reqId, std::nullopt);
        return;
    }

    const auto employeeId = EmployeeId{ query->value(0).toULongLong() };

    if (query->value(1).isNull()) {
        emit errorOccurred(reqId, tr("Active employee %1 was not found.")
                                       .arg(static_cast<qulonglong>(employeeId.value)));
        return;
    }

    const QString position = query->value(1).toString();
    const auto role = parseEmployeeRole(position);
    if (!role.has_value()) {
        emit errorOccurred(reqId, tr("Unknown employee role in database: %1")
                                       .arg(position));
        return;
    }

    emit searchFinished(reqId, EmployeeInfo{employeeId, *role});
}
