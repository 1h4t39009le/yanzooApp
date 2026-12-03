#include "SqlAuthRepo.hpp"
#include <QSqlError>
#include <QVariant>
#include <utility>
#include "Core/Sql/Repo/SqlHelpers.hpp"
using namespace Qt::StringLiterals;

namespace {

std::optional<AuthRepo::EmployeeInfo> parseEmployee(Repo* repo, RequestId reqId, const QSqlQuery& q)
{
    const auto employeeId = EmployeeId{q.value("employee_id").toULongLong()};
    const QVariant position = q.value("position");

    if (position.isNull()) {
        emit repo->errorOccurred(reqId, AuthRepo::tr("Active employee %1 was not found.")
                                            .arg(static_cast<qulonglong>(employeeId.value)));
        return std::nullopt;
    }

    const auto role = parseEmployeeRole(position.toString());
    if (!role) {
        emit repo->errorOccurred(reqId, AuthRepo::tr("Unknown employee role in database: %1")
                                            .arg(position.toString()));
        return std::nullopt;
    }

    return AuthRepo::EmployeeInfo{employeeId, *role};
}

} // namespace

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

    auto employee = parseEmployee(this, reqId, *query);
    if (!employee) {
        return;
    }

    emit searchFinished(reqId, std::move(*employee));
}
