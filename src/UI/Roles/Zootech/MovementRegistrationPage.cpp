#include "MovementRegistrationPage.hpp"
#include <QComboBox>
#include <QDateTimeEdit>
#include <QFormLayout>
#include <QPushButton>
MovementRegistrationPage::MovementRegistrationPage(QWidget* parent): QWidget(parent),
 m_animals(new QComboBox(this)),m_from(new QComboBox(this)),m_to(new QComboBox(this)),
 m_date(new QDateTimeEdit(QDateTime::currentDateTime(),this)){
 auto* form=new QFormLayout(this);
 form->addRow(tr("Animal"),m_animals); form->addRow(tr("From enclosure"),m_from); form->addRow(tr("To enclosure"),m_to); form->addRow(tr("Date"),m_date);
 auto* btn=new QPushButton(tr("Register movement"),this); form->addRow(btn);
 connect(btn,&QPushButton::clicked,this,&MovementRegistrationPage::onRegister);
}
void MovementRegistrationPage::setAvailableAnimals(const QList<ZootechData::AnimalInfo>& list){ m_animals->clear(); for(const auto& a:list) m_animals->addItem(a.nickname.isEmpty()?a.species:a.nickname,a.id); }
void MovementRegistrationPage::setAvailableEnclosures(const QList<ZootechData::EnclosureInfo>& list){ m_from->clear(); m_to->clear(); for(const auto& e:list){ m_from->addItem(e.name,e.id); m_to->addItem(e.name,e.id); } }
void MovementRegistrationPage::onRegister(){ emit registerRequested(AnimalId{static_cast<quint64>(m_animals->currentData().toInt())},EnclosureId{static_cast<quint64>(m_from->currentData().toInt())},EnclosureId{static_cast<quint64>(m_to->currentData().toInt())},m_date->dateTime()); }