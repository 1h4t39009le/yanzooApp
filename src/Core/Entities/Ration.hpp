#pragma once
#include <QList>
#include <QString>
#include "Ids.hpp"

struct RationIngredient {
    QString name;
    int amount{0};
    QString unit;
};

struct Ration {
    RationId id;
    QString name;
    QString frequency;
    QList<RationIngredient> ingredients;
};
