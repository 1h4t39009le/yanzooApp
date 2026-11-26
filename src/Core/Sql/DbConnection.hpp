#pragma once
#include <QSqlDatabase>
#include <QString>
#include <optional>

class QSqlQuery;

class DbConnection {
public:
    explicit DbConnection(QSqlDatabase db);
    bool ensureOpen(QString* outError = nullptr);
    QSqlQuery createQuery() const;
private:
    QSqlDatabase m_db;
};