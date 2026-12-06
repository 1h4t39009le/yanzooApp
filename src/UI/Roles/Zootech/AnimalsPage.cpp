#include "AnimalsPage.hpp"
#include <QListWidget>
#include <QListWidgetItem>
#include <QVBoxLayout>
ZootechAnimalsPage::ZootechAnimalsPage(QWidget* parent): QWidget(parent),m_list(new QListWidget(this)){
 setLayout(new QVBoxLayout(this)); layout()->addWidget(m_list);
 connect(m_list,&QListWidget::currentRowChanged,this,&ZootechAnimalsPage::onClicked);
}
void ZootechAnimalsPage::setAnimals(const QList<ZootechData::AnimalInfo>& list){ m_list->clear(); for(const auto& a:list){ auto* it=new QListWidgetItem(QStringLiteral("%1: %2, %3").arg(a.nickname.isEmpty()?a.species:a.nickname,a.species).arg(a.age)); it->setData(Qt::UserRole,a.id); m_list->addItem(it); } }
void ZootechAnimalsPage::onClicked(int row){ if(row>=0) emit animalSelected(m_list->item(row)->data(Qt::UserRole).toInt()); }