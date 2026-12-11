#include "ZootechNavigableWidget.hpp"
#include "ui_ZootechNavigableWidget.h"

#include "Pages/ZootechAnimalsPage.hpp"
#include "Pages/ZootechEnclosurePage.hpp"
#include "Pages/ZootechAnimalPage.hpp"

ZootechNavigableWidget::ZootechNavigableWidget(QWidget* parent)
    : NavigableWidget(parent)
    , ui(std::make_unique<Ui::ZootechNavigableWidget>())
{
    ui->setupUi(this);

    m_enclosureActions = ui->enclosurePage->actions();
    m_animalActions = ui->animalPage->actions();
}

ZootechNavigableWidget::~ZootechNavigableWidget() = default;

ZootechEnclosurePage* ZootechNavigableWidget::enclosurePage() const
{
    return ui->enclosurePage;
}

ZootechAnimalsPage* ZootechNavigableWidget::animalsPage() const
{
    return ui->animalsPage;
}

ZootechAnimalPage* ZootechNavigableWidget::animalPage() const
{
    return ui->animalPage;
}

void ZootechNavigableWidget::loadPage(int index)
{
    if (index < 0 || index >= ui->pageStack->count()) {
        return;
    }

    ui->pageStack->setCurrentIndex(index);
    m_currentIndex = index;
    emitPageLoaded(index, titleFor(index), actionsFor(index));
}

void ZootechNavigableWidget::retranslateUi()
{
    ui->retranslateUi(this);
    loadPage(m_currentIndex);
}

QString ZootechNavigableWidget::titleFor(int index) const
{
    switch (index) {
    case 0:
        return tr("Enclosures");
    case 1:
        return tr("Animals");
    case 2:
        return tr("Animal");
    default:
        return {};
    }
}

QList<QAction*> ZootechNavigableWidget::actionsFor(int index) const
{
    switch (index) {
    case 0:
        return m_enclosureActions;
    case 2:
        return m_animalActions;
    default:
        return {};
    }
}
