#pragma once

#include <QDateTime>
#include <QList>
#include <QString>

// UI-представление данных роли «Зоотехник».
// Источник — Core/Session/ZootechSession; страницы получают готовые списки
// через setEnclosures()/setAnimals() и не зависят от Core напрямую.
namespace ZootechData {

struct EnclosureInfo {
    int id{0};
    QString name;
    int animalCount{0};
    int capacity{0};
};

struct AnimalInfo {
    int id{0};
    int enclosureId{0};
    QString species;
    QString nickname;
    QString gender;
    int age{0};
    int rationId{0};
};

struct AnimalDetails {
    AnimalInfo base;
    QString feedingFrequency;
    QString rationName;
};

struct RationInfo {
    int id{0};
    QString name;
    QString frequency;
};

struct RationIngredient {
    QString name;
    QString amountWithUnit; // для отображения в карточке животного
    int amount{0};
    QString unit;
};

struct FeedingEntryInfo {
    QDateTime date;
    QString notes;
};

} // namespace ZootechData
