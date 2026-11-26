#include "DbConnection.hpp"
#include <QCoreApplication>
#include <QSqlQuery>
#include <utility>

DbConnection::DbConnection(QSqlDatabase db)
	: m_db{std::move(db)}
{}

bool DbConnection::ensureOpen(QString* outError){
	if (m_db.isOpen()) {
        return true;
    }
    if (m_db.open()) {
        return true;
    }
    if (outError) {
        *outError = QCoreApplication::translate(
            "DbConnection", "Database connection lost and could not be restored.");
    }
    return false;
}

QSqlQuery DbConnection::createQuery() const{
	return QSqlQuery(m_db);
}
