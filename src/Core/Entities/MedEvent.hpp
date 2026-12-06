#pragma once
#include <QString>
#include <QDateTime>
#include "Ids.hpp"
#include "MedEventType.hpp"

struct MedEvent {
	MedEventId id;
	AnimalId animalId;
	QDateTime date;
	MedEventType type;

	QString nickname;
	QString species;
	int age{0};
};