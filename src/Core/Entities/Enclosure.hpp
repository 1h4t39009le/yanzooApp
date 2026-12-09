#pragma once
#include <QString>
#include "Ids.hpp"

struct Enclosure {
    EnclosureId id;
    QString name;
    int animalCount{0};
    int maxHoursSinceFed{0};
    int capacity{0};
};
