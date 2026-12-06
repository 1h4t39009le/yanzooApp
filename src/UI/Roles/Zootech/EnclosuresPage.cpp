#include "EnclosuresPage.hpp"
#include <QListWidget>
#include <QListWidgetItem>
#include <QVBoxLayout>
EnclosuresPage::EnclosuresPage(QWidget* parent): QWidget(parent),m_list(new QListWidget(this)){
 setLayout(new QVBoxLayout(this)); layout()->addWidget(m_list);
 connect(m_list,&QListWidget::currentRowChanged,this,&EnclosuresPage::onClicked);
}
void EnclosuresPage::setEnclosures(const QList<ZootechData::EnclosureInfo>& list){ m_list->clear(); for(const auto& e:list){ auto* it=new QListWidgetItem(QStringLiteral("%1 — %2 animals").arg(e.name).arg(e.animalCount)); it->setData(Qt::UserRole,e.id); m_list->addItem(it); } }
void EnclosuresPage::onClicked(int row){ if(row>=0) emit enclosureSelected(m_list->item(row)->data(Qt::UserRole).toInt()); }