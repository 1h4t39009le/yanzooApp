#pragma once
#include <QString>
#include <QDate>
#include "Ids.hpp"
#include "MedEventType.hpp"

struct MedEvent {
	MedEventId id;
	AnimalId animalId;
	QDate date;
	MedEventType type;

	QString nickname;
	QString species;
	int age{0};
};