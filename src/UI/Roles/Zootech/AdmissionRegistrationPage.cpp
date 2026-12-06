#include "AdmissionRegistrationPage.hpp"
#include <QComboBox>
#include <QDateEdit>
#include <QFormLayout>
#include <QLineEdit>
#include <QPushButton>
AdmissionRegistrationPage::AdmissionRegistrationPage(QWidget* parent): QWidget(parent),
 m_enclosures(new QComboBox(this)), m_rations(new QComboBox(this)),
 m_nickname(new QLineEdit(this)), m_species(new QLineEdit(this)), m_gender(new QLineEdit(this)),
 m_birth(new QDateEdit(QDate::currentDate(),this)), m_admission(new QDateEdit(QDate::currentDate(),this)){
 auto* form=new QFormLayout(this);
 form->addRow(tr("Nickname"),m_nickname); form->addRow(tr("Species"),m_species); form->addRow(tr("Gender"),m_gender);
 form->addRow(tr("Birth date"),m_birth); form->addRow(tr("Admission date"),m_admission);
 form->addRow(tr("Enclosure"),m_enclosures); form->addRow(tr("Ration"),m_rations);
 auto* btn=new QPushButton(tr("Register admission"),this); form->addRow(btn);
 connect(btn,&QPushButton::clicked,this,&AdmissionRegistrationPage::onRegister);
}
void AdmissionRegistrationPage::setAvailableEnclosures(const QList<ZootechData::EnclosureInfo>& list){ m_enclosures->clear(); for(const auto& e:list) m_enclosures->addItem(e.name,e.id); }
void AdmissionRegistrationPage::setAvailableRations(const QList<ZootechData::RationInfo>& list){ m_rations->clear(); for(const auto& r:list) m_rations->addItem(r.name,r.id); }
void AdmissionRegistrationPage::onRegister(){
 emit registerRequested(m_nickname->text(),m_species->text(),m_gender->text(),m_birth->date(),
  EnclosureId{static_cast<quint64>(m_enclosures->currentData().toInt())},RationId{static_cast<quint64>(m_rations->currentData().toInt())},m_admission->date());
}