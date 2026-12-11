#pragma once

#include <QList>

#include "Widgets/TrWidget.hpp"
#include "ZootechData.hpp"

class ListPageWidget;

class ZootechAnimalsPage : public TrWidget
{
    Q_OBJECT

public:
    explicit ZootechAnimalsPage(QWidget* parent = nullptr);
    ~ZootechAnimalsPage() override;

    void setAnimals(const QList<ZootechData::AnimalInfo>& animals);
    void setUnavailable();

signals:
    void animalSelected(int animalId);

protected:
    void showEvent(QShowEvent* event) override;
    void retranslateUi() override;

private:
    void rebuild();
    QString emptyText() const;

    ListPageWidget* m_list{nullptr};
    QList<ZootechData::AnimalInfo> m_animals;
};
