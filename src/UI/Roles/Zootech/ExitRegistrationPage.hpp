#pragma once
#include <QDate>
#include <QList>
#include <QWidget>
#include "Core/Entities/Ids.hpp"
#include "ZootechData.hpp"
class QComboBox; class QDateEdit;
class ExitRegistrationPage : public QWidget {
    Q_OBJECT
public: explicit ExitRegistrationPage(QWidget* parent=nullptr);
public slots: void setAvailableAnimals(const QList<ZootechData::AnimalInfo>& list);
signals: void registerRequested(AnimalId animal,QDate date);
private slots: void onRegister();
private: QComboBox* m_animals; QDateEdit* m_date;
};