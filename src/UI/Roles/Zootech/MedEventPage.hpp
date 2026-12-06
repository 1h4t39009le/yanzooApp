#pragma once
#include <QDateTime>
#include <QList>
#include <QWidget>
#include "Core/Entities/Ids.hpp"
#include "Core/Entities/MedEventType.hpp"
#include "ZootechData.hpp"
class QComboBox; class QDateTimeEdit; class QLabel;
class MedEventPage : public QWidget {
    Q_OBJECT
public: explicit MedEventPage(QWidget* parent=nullptr);
public slots:
 void setAnimalId(AnimalId id);
 void setAvailableVets(const QList<ZootechData::VetInfo>& list);
signals: void assignRequested(AnimalId animal,EmployeeId vet,MedEventType type,QDateTime date);
private slots: void onAssign();
private: QComboBox* m_vets; QComboBox* m_types; QDateTimeEdit* m_date; QLabel* m_animal; AnimalId m_id{};
};