#pragma once
#include <QCoreApplication>
#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QStringList>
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

inline QString sqlErrorMessage()
{
    return QCoreApplication::translate("SqlHelpers", "Repository request query error");
}

inline bool execQuery(Repo* repo, QSqlQuery& query, RequestId reqId)
{
    if (!query.exec()) {
        const QSqlError error = query.lastError();
        qWarning() << "[SQL]" << error.text() << "native" << error.nativeErrorCode();
        emit repo->errorOccurred(reqId, sqlErrorMessage());
        return false;
    }
    return true;
}

// Процедуры возвращают @errc OUTPUT: 0 — успех, 1..N — код ошибки из сообщений.
inline bool emitCommandError(Repo* repo, RequestId reqId, QSqlQuery& query,
                             const QStringList& messages)
{
    const int code = query.boundValue(":errc").toInt();
    if (code == 0) {
        return false;
    }

    const QString message = (code > 0 && code <= messages.size())
        ? messages.at(code - 1)
        : QCoreApplication::translate("SqlHelpers", "Unknown database error.");
    emit repo->errorOccurred(reqId, message);
    return true;
}

