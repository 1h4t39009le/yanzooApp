#pragma once
#include <QList>
#include <QString>
#include <QDateTime>
#include "Ids.hpp"
#include "MedEventType.hpp"

struct MedHistoryEntry {
	QDateTime date;
	MedEventType type;
	QString result;
};

struct MedHistory {
	QList<MedHistoryEntry> entries;
};