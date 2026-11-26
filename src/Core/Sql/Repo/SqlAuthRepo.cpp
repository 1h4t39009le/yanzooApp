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

    query->prepare(u8R"(
        SELECT l.employee_id, e.position
        FROM LoginTable l
        LEFT JOIN Employee e ON e.employee_id = l.employee_id
        AND e.condition = N'Действующий'
        WHERE l.login = :login
    )");
    query->bindValue(":login"_L1, login);

    if (!query->exec()) {
        emit errorOccurred(reqId, tr("Authorization error: %1")
                                       .arg(query->lastError().text()));
        return;
    }

    if (!query->next()) {
        emit searchFinished(reqId, std::nullopt);
        return;
    }

    const auto employeeId = EmployeeId{ query->value(0).toULongLong() };
    const QVariant position = query->value(1);

    if (position.isNull()) {
        emit errorOccurred(reqId, tr("Active employee %1 was not found.")
                                       .arg(static_cast<qulonglong>(employeeId.value)));
        return;
    }

    const auto role = parseEmployeeRole(position.toString());
    if (!role.has_value()) {
        emit errorOccurred(reqId, tr("Unknown employee role in database: %1")
                                       .arg(position.toString()));
        return;
    }

    emit searchFinished(reqId, EmployeeInfo{employeeId, *role});
}
