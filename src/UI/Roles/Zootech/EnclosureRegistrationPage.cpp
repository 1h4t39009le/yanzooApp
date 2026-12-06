#include "EnclosureRegistrationPage.hpp"
#include <QComboBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
EnclosureRegistrationPage::EnclosureRegistrationPage(QWidget* parent): QWidget(parent),m_name(new QLineEdit(this)),m_type(new QComboBox(this)),m_capacity(new QSpinBox(this)){
 m_type->addItems({tr("Вольер"),tr("Аквариум")}); m_capacity->setRange(1,1000); m_capacity->setValue(10);
 auto* form=new QFormLayout(this); form->addRow(tr("Name"),m_name); form->addRow(tr("Type"),m_type); form->addRow(tr("Capacity"),m_capacity);
 auto* btn=new QPushButton(tr("Register enclosure"),this); form->addRow(btn);
 connect(btn,&QPushButton::clicked,this,&EnclosureRegistrationPage::onRegister);
}
void EnclosureRegistrationPage::onRegister(){ emit registerRequested(m_name->text(),m_type->currentText(),m_capacity->value()); }