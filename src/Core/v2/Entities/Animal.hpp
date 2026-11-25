#pragma once
#include <QString>
#include "Ids.hpp"

struct Animal {
    AnimalId id;
    EnclosureId enclosureId;
    RationId rationId;
    QString species;
    QString nickname;
    QString gender;
    int age{0};
    int hoursSinceFed{0};
    int fedTodayCount{0};
};
