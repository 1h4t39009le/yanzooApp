#pragma once
#include <QSqlError>
#include <QSqlQuery>
#include <optional>
#include "Core/Repo/Repo.hpp"
#include "Core/Sql/DbConnection.hpp"

inline std::optional<QSqlQuery> openQuery(Repo* repo, DbConnection* db, RequestId reqId)
{
    QString error;
    if (!db->ensureOpen(&error)) {
        emit repo->errorOccurred(reqId, error);
        return std::nullopt;
    }
    return db->createQuery();
}

inline bool execQuery(Repo* repo, QSqlQuery& query, RequestId reqId)
{
    if (!query.exec()) {
        emit repo->errorOccurred(reqId, query.lastError().text());
        return false;
    }
    return true;
}

