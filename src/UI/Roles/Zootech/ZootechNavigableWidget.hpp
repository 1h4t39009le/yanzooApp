#pragma once

#include <QList>
#include <QWidget>
#include <memory>

#include "Widgets/NavigableWidget.hpp"

class QAction;
class ZootechEnclosurePage;
class ZootechAnimalsPage;
class ZootechAnimalPage;

namespace Ui {
class ZootechNavigableWidget;
}

// Владеет страницами Zootech и метаданными для верхней панели:
// заголовком и списками действий, которые нужно показать на каждой странице.
class ZootechNavigableWidget : public NavigableWidget
{
    Q_OBJECT

public:
    explicit ZootechNavigableWidget(QWidget* parent = nullptr);
    ~ZootechNavigableWidget() override;

    ZootechEnclosurePage* enclosurePage() const;
    ZootechAnimalsPage* animalsPage() const;
    ZootechAnimalPage* animalPage() const;

public slots:
    void loadPage(int index) override;

protected:
    void retranslateUi() override;

private:
    QString titleFor(int index) const;
    QList<QAction*> actionsFor(int index) const;

    std::unique_ptr<Ui::ZootechNavigableWidget> ui;
    QList<QAction*> m_enclosureActions;
    QList<QAction*> m_animalActions;
    int m_currentIndex{0};
};
