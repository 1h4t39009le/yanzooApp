#pragma once
#include <QList>
#include <QWidget>
#include "ZootechData.hpp"
class QListWidget;
class ZootechAnimalsPage : public QWidget {
    Q_OBJECT
public: explicit ZootechAnimalsPage(QWidget* parent=nullptr);
public slots: void setAnimals(const QList<ZootechData::AnimalInfo>& list);
signals: void animalSelected(int id);
private slots: void onClicked(int row);
private: QListWidget* m_list;
};