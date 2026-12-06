#include "AnimalDetailPage.hpp"
#include <QComboBox>
#include <QDateEdit>
#include <QDateTimeEdit>
#include <QFormLayout>
#include <QLabel>
#include <QPushButton>
#include <QTabWidget>
#include <QVBoxLayout>
AnimalDetailPage::AnimalDetailPage(QWidget* parent): QWidget(parent),m_card(new QLabel(this)),m_ration(new QLabel(this)),
 m_to(new QComboBox(this)),m_moveDate(new QDateTimeEdit(QDateTime::currentDateTime(),this)),m_exitDate(new QDateEdit(QDate::currentDate(),this)),
 m_rations(new QComboBox(this)),m_vets(new QComboBox(this)),m_types(new QComboBox(this)),m_medDate(new QDateTimeEdit(QDateTime::currentDateTime(),this)){
 m_types->addItem(tr("Осмотр"),static_cast<int>(MedEventType::CheckUp)); m_types->addItem(tr("Вакцинация"),static_cast<int>(MedEventType::Vaccination)); m_types->addItem(tr("Лечение"),static_cast<int>(MedEventType::Treatment));
 auto* root=new QVBoxLayout(this); root->addWidget(m_card); root->addWidget(m_ration);
 auto* hist=new QPushButton(tr("Feeding history"),this); root->addWidget(hist); connect(hist,&QPushButton::clicked,this,&AnimalDetailPage::feedingHistoryRequested);
 auto* tabs=new QTabWidget(this); root->addWidget(tabs);
 auto* move=new QWidget(tabs); auto* mf=new QFormLayout(move); mf->addRow(tr("To enclosure"),m_to); mf->addRow(tr("Date"),m_moveDate); auto* mb=new QPushButton(tr("Move"),move); mf->addRow(mb); tabs->addTab(move,tr("Movement"));
 auto* ex=new QWidget(tabs); auto* ef=new QFormLayout(ex); ef->addRow(tr("Exit date"),m_exitDate); auto* eb=new QPushButton(tr("Send to rest"),ex); ef->addRow(eb); tabs->addTab(ex,tr("Exit"));
 auto* ra=new QWidget(tabs); auto* rf=new QFormLayout(ra); rf->addRow(tr("Ration"),m_rations); auto* rb=new QPushButton(tr("Change ration"),ra); rf->addRow(rb); tabs->addTab(ra,tr("Ration"));
 auto* me=new QWidget(tabs); auto* mform=new QFormLayout(me); mform->addRow(tr("Vet"),m_vets); mform->addRow(tr("Type"),m_types); mform->addRow(tr("Date"),m_medDate); auto* mbtn=new QPushButton(tr("Assign med event"),me); mform->addRow(mbtn); tabs->addTab(me,tr("Med event"));
 connect(mb,&QPushButton::clicked,this,&AnimalDetailPage::onMove); connect(eb,&QPushButton::clicked,this,&AnimalDetailPage::onExit);
 connect(rb,&QPushButton::clicked,this,&AnimalDetailPage::onRation); connect(mbtn,&QPushButton::clicked,this,&AnimalDetailPage::onMedEvent);
}
void AnimalDetailPage::setAnimal(const ZootechData::AnimalInfo& a){ m_id=AnimalId{static_cast<quint64>(a.id)}; m_from=EnclosureId{static_cast<quint64>(a.enclosureId)}; m_card->setText(QStringLiteral("%1 (%2), %3, %4 y").arg(a.nickname.isEmpty()?a.species:a.nickname,a.species,a.gender).arg(a.age)); }
void AnimalDetailPage::setRation(const ZootechData::RationInfo& r){ m_ration->setText(QStringLiteral("%1 — %2").arg(r.name,r.frequency)); }
void AnimalDetailPage::setAvailableEnclosures(const QList<ZootechData::EnclosureInfo>& list){ m_to->clear(); for(const auto& e:list) m_to->addItem(e.name,e.id); }
void AnimalDetailPage::setAvailableRations(const QList<ZootechData::RationInfo>& list){ m_rations->clear(); for(const auto& r:list) m_rations->addItem(r.name,r.id); }
void AnimalDetailPage::setAvailableVets(const QList<ZootechData::VetInfo>& list){ m_vets->clear(); for(const auto& v:list) m_vets->addItem(v.name,v.id); if(list.isEmpty()) m_vets->addItem(QStringLiteral("Vet #3"),3); }
void AnimalDetailPage::onMove(){ emit movementRequested(m_id,m_from,EnclosureId{static_cast<quint64>(m_to->currentData().toInt())},m_moveDate->dateTime()); }
void AnimalDetailPage::onExit(){ emit exitRequested(m_id,m_exitDate->date()); }
void AnimalDetailPage::onRation(){ emit rationRequested(m_id,RationId{static_cast<quint64>(m_rations->currentData().toInt())}); }
void AnimalDetailPage::onMedEvent(){ emit medEventRequested(m_id,EmployeeId{static_cast<quint64>(m_vets->currentData().toInt())},static_cast<MedEventType>(m_types->currentData().toInt()),m_medDate->dateTime()); }