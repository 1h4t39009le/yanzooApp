#include "MedEventPage.hpp"
#include <QComboBox>
#include <QDateTimeEdit>
#include <QFormLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
MedEventPage::MedEventPage(QWidget* parent): QWidget(parent),m_vets(new QComboBox(this)),m_types(new QComboBox(this)),m_date(new QDateTimeEdit(QDateTime::currentDateTime(),this)),m_animal(new QLabel(this)){
 m_types->addItem(tr("Осмотр"),static_cast<int>(MedEventType::CheckUp)); m_types->addItem(tr("Вакцинация"),static_cast<int>(MedEventType::Vaccination)); m_types->addItem(tr("Лечение"),static_cast<int>(MedEventType::Treatment));
 auto* root=new QVBoxLayout(this); auto* form=new QFormLayout; form->addRow(tr("Animal"),m_animal); form->addRow(tr("Vet"),m_vets); form->addRow(tr("Type"),m_types); form->addRow(tr("Date"),m_date); root->addLayout(form);
 auto* btn=new QPushButton(tr("Assign med event"),this); root->addWidget(btn);
 connect(btn,&QPushButton::clicked,this,&MedEventPage::onAssign);
}
void MedEventPage::setAnimalId(AnimalId id){ m_id=id; m_animal->setText(QStringLiteral("#%1").arg(id.value)); }
void MedEventPage::setAvailableVets(const QList<ZootechData::VetInfo>& list){ m_vets->clear(); for(const auto& v:list) m_vets->addItem(v.name,v.id); if(list.isEmpty()) m_vets->addItem(QStringLiteral("Vet #3"),3); }
void MedEventPage::onAssign(){ emit assignRequested(m_id,EmployeeId{static_cast<quint64>(m_vets->currentData().toInt())},static_cast<MedEventType>(m_types->currentData().toInt()),m_date->dateTime()); }