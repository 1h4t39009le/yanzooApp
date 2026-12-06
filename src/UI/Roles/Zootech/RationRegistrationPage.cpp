#include "RationRegistrationPage.hpp"
#include <QFormLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
RationRegistrationPage::RationRegistrationPage(QWidget* parent): QWidget(parent),
 m_name(new QLineEdit(this)),m_frequency(new QLineEdit(this)),m_feed(new QLineEdit(this)),m_amount(new QSpinBox(this)),m_unit(new QLineEdit(this)){
 m_amount->setRange(1,10000); m_unit->setText(tr("кг"));
 auto* form=new QFormLayout(this); form->addRow(tr("Name"),m_name); form->addRow(tr("Frequency"),m_frequency);
 form->addRow(tr("Feed"),m_feed); form->addRow(tr("Amount"),m_amount); form->addRow(tr("Unit"),m_unit);
 auto* btn=new QPushButton(tr("Register ration"),this); form->addRow(btn);
 connect(btn,&QPushButton::clicked,this,&RationRegistrationPage::onRegister);
}
void RationRegistrationPage::onRegister(){ QList<RationIngredient> items{{m_feed->text(),m_amount->value(),m_unit->text()}}; emit registerRequested(m_name->text(),m_frequency->text(),items); }