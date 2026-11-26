#include "SqlAuthRepo.hpp"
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
        u8"SELECT employee_id, position "
        u8"FROM Employee "
        u8"WHERE full_name = :login AND condition = N'Действующий'"
    );
    query->bindValue(":login"_L1, login);

    if (!execQuery(this, *query, reqId)) {
        return;
    }

    if (!query->next()) {
        emit searchFinished(reqId, std::nullopt);
        return;
    }

    const auto id = EmployeeId{ query->value(0).toULongLong() };
    const auto role = parseEmployeeRole(query->value(1).toString());

    if (!role.has_value()) {
        emit errorOccurred(reqId, tr("Unknown employee role in database."));
        return;
    }

    emit searchFinished(reqId, EmployeeInfo{ id, *role });
}
