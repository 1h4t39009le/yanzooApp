#pragma once
#include <QList>
#include <QWidget>
#include "ZootechData.hpp"
class QListWidget;
class EnclosuresPage : public QWidget {
    Q_OBJECT
public: explicit EnclosuresPage(QWidget* parent=nullptr);
public slots: void setEnclosures(const QList<ZootechData::EnclosureInfo>& list);
signals: void enclosureSelected(int id);
private slots: void onClicked(int row);
private: QListWidget* m_list;
};