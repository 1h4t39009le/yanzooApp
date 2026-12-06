#pragma once

#include <QDateTime>
#include <QList>
#include <QString>
#include "Ids.hpp"

struct FeedingEntry {
    AnimalId animalId;
    QDateTime date;
    QString notes;
};

struct FeedingHistory {
    QList<FeedingEntry> entries;
};
