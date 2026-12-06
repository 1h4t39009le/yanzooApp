#pragma once
#include <QDateTime>
#include <QList>
#include <QWidget>
#include "Core/Entities/Ids.hpp"
#include "ZootechData.hpp"
class QComboBox; class QDateTimeEdit;
class MovementRegistrationPage : public QWidget {
    Q_OBJECT
public: explicit MovementRegistrationPage(QWidget* parent=nullptr);
public slots:
 void setAvailableAnimals(const QList<ZootechData::AnimalInfo>& list);
 void setAvailableEnclosures(const QList<ZootechData::EnclosureInfo>& list);
signals:
 void registerRequested(AnimalId animal,EnclosureId from,EnclosureId to,QDateTime date);
private slots: void onRegister();
private: QComboBox* m_animals; QComboBox* m_from; QComboBox* m_to; QDateTimeEdit* m_date;
};