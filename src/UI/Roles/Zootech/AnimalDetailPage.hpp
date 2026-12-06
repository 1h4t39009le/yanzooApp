#pragma once
#include <QDateTime>
#include <QList>
#include <QWidget>
#include "Core/Entities/Ids.hpp"
#include "Core/Entities/MedEventType.hpp"
#include "ZootechData.hpp"
class QComboBox; class QDateEdit; class QDateTimeEdit; class QLabel; class QTabWidget;
class AnimalDetailPage : public QWidget {
    Q_OBJECT
public:
 explicit AnimalDetailPage(QWidget* parent=nullptr);
public slots:
 void setAnimal(const ZootechData::AnimalInfo& animal);
 void setRation(const ZootechData::RationInfo& ration);
 void setAvailableEnclosures(const QList<ZootechData::EnclosureInfo>& list);
 void setAvailableRations(const QList<ZootechData::RationInfo>& list);
 void setAvailableVets(const QList<ZootechData::VetInfo>& list);
signals:
 void movementRequested(AnimalId animal,EnclosureId from,EnclosureId to,QDateTime date);
 void exitRequested(AnimalId animal,QDate date);
 void rationRequested(AnimalId animal,RationId ration);
 void medEventRequested(AnimalId animal,EmployeeId vet,MedEventType type,QDateTime date);
 void feedingHistoryRequested();
private slots:
 void onMove(); void onExit(); void onRation(); void onMedEvent();
private:
 QLabel* m_card; QLabel* m_ration; QComboBox* m_to; QDateTimeEdit* m_moveDate; QDateEdit* m_exitDate;
 QComboBox* m_rations; QComboBox* m_vets; QComboBox* m_types; QDateTimeEdit* m_medDate;
 AnimalId m_id{}; EnclosureId m_from{};
};