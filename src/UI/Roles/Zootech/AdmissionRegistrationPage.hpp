#pragma once
#include <QDate>
#include <QList>
#include <QWidget>
#include "Core/Entities/Ids.hpp"
#include "ZootechData.hpp"
class QComboBox; class QDateEdit; class QLineEdit;
class AdmissionRegistrationPage : public QWidget {
    Q_OBJECT
public: explicit AdmissionRegistrationPage(QWidget* parent=nullptr);
public slots:
 void setAvailableEnclosures(const QList<ZootechData::EnclosureInfo>& list);
 void setAvailableRations(const QList<ZootechData::RationInfo>& list);
signals:
 void registerRequested(const QString& nickname,const QString& species,const QString& gender,QDate birth,EnclosureId enclosure,RationId ration,QDate admission);
private slots: void onRegister();
private:
 QComboBox* m_enclosures; QComboBox* m_rations; QLineEdit* m_nickname; QLineEdit* m_species; QLineEdit* m_gender; QDateEdit* m_birth; QDateEdit* m_admission;
};