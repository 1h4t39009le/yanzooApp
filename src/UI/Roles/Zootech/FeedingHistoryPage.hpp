#pragma once
#include <QList>
#include <QWidget>
#include "ZootechData.hpp"
class QListWidget;
class FeedingHistoryPage : public QWidget {
    Q_OBJECT
public: explicit FeedingHistoryPage(QWidget* parent=nullptr);
public slots: void setHistory(const QList<ZootechData::FeedingEntryInfo>& list);
private: QListWidget* m_list;
};