#ifndef VETDATA_HPP
#define VETDATA_HPP

#include <QDateTime>
#include <QString>

#include "Core/Entities/MedEventType.hpp"

// Представление данных роли «Ветеринарный врач» на стороне UI.
//
// Источник — Core/Session/VetSession. Страницы получают готовые списки
// через setEvents()/setHistory() и не зависят от Core напрямую.

inline QString medEventTypeName(MedEventType type)
{
    switch (type) {
    case MedEventType::CheckUp:     return QStringLiteral("Осмотр");
    case MedEventType::Vaccination: return QStringLiteral("Вакцинация");
    case MedEventType::Treatment:   return QStringLiteral("Лечение");
    }
    return {};
}
namespace VetData {

struct MedicalEventInfo {
    int id = 0;
    int animalId = 0;
    QString type;
    QString nickname;
    QDateTime date;
    QString species;
    int age = 0;
};

struct AnimalInfo {
    int id = 0;
    int enclosureId = 0;
    QString species;
    QString nickname;
    QString gender;
    int age = 0;
    int hoursSinceFed = 0;
    int rationId = 0;
};

struct MedicalHistoryEntry {
    QDateTime date;
    QString type;
    QString result;
};

} // namespace VetData

#endif // VETDATA_HPP
