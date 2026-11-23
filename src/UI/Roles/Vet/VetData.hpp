#ifndef VETDATA_HPP
#define VETDATA_HPP

#include <QDateTime>
#include <QString>

// Представление данных роли «Ветеринарный врач» на стороне UI.
//
// Источник — Core/UserSession/VetAccessView. Страницы получают готовые списки
// через setEvents()/setHistory() и не зависят от Core напрямую.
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
    int animalId = 0;
    QDateTime date;
    QString type;
    QString result;
};

} // namespace VetData

#endif // VETDATA_HPP
