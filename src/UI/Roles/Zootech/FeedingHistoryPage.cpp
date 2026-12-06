#include "FeedingHistoryPage.hpp"
#include <QListWidget>
#include <QListWidgetItem>
#include <QVBoxLayout>
FeedingHistoryPage::FeedingHistoryPage(QWidget* parent): QWidget(parent),m_list(new QListWidget(this)){ setLayout(new QVBoxLayout(this)); layout()->addWidget(m_list); }
void FeedingHistoryPage::setHistory(const QList<ZootechData::FeedingEntryInfo>& list){ m_list->clear(); for(const auto& e:list) m_list->addItem(QStringLiteral("%1 — %2").arg(e.date,e.notes)); }