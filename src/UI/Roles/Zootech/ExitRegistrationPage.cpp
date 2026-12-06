#include "ExitRegistrationPage.hpp"
#include <QComboBox>
#include <QDateEdit>
#include <QFormLayout>
#include <QPushButton>
ExitRegistrationPage::ExitRegistrationPage(QWidget* parent): QWidget(parent),m_animals(new QComboBox(this)),m_date(new QDateEdit(QDate::currentDate(),this)){
 auto* form=new QFormLayout(this); form->addRow(tr("Animal"),m_animals); form->addRow(tr("Exit date"),m_date);
 auto* btn=new QPushButton(tr("Register exit"),this); form->addRow(btn);
 connect(btn,&QPushButton::clicked,this,&ExitRegistrationPage::onRegister);
}
void ExitRegistrationPage::setAvailableAnimals(const QList<ZootechData::AnimalInfo>& list){ m_animals->clear(); for(const auto& a:list) m_animals->addItem(a.nickname.isEmpty()?a.species:a.nickname,a.id); }
void ExitRegistrationPage::onRegister(){ emit registerRequested(AnimalId{static_cast<quint64>(m_animals->currentData().toInt())},m_date->date()); }