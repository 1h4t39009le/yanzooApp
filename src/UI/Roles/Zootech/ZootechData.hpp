#pragma once
#include <QString>
namespace ZootechData {
struct EnclosureInfo { int id{0}; QString name; int animalCount{0}; };
struct AnimalInfo { int id{0}; int enclosureId{0}; QString species; QString nickname; QString gender; int age{0}; int hoursSinceFed{0}; };
struct RationInfo { int id{0}; QString name; QString frequency; };
struct VetInfo { int id{0}; QString name; };
struct FeedingEntryInfo { QString date; QString notes; };
}