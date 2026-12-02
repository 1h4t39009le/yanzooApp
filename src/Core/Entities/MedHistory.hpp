#pragma once
#include <QList>
#include <QString>
#include <QDate>
#include "Ids.hpp"
#include "MedEventType.hpp"

struct MedHistoryEntry {
	QDate date;
	MedEventType type;
	QString result;
};

struct MedHistory {
	QList<MedHistoryEntry> entries;
};