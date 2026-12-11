#include "KeeperNavigableWidget.hpp"
#include "ui_KeeperNavigableWidget.h"

#include "Pages/AnimalsPage.hpp"
#include "Pages/EnclosurePage.hpp"
#include "Pages/FeedingPage.hpp"

KeeperNavigableWidget::KeeperNavigableWidget(QWidget* parent)
    : NavigableWidget(parent)
    , ui(std::make_unique<Ui::KeeperNavigableWidget>())
{
    ui->setupUi(this);
}

KeeperNavigableWidget::~KeeperNavigableWidget() = default;

EnclosurePage* KeeperNavigableWidget::enclosurePage() const
{
    return ui->enclosurePage;
}

AnimalsPage* KeeperNavigableWidget::animalsPage() const
{
    return ui->animalsPage;
}

FeedingPage* KeeperNavigableWidget::feedingPage() const
{
    return ui->feedingPage;
}

void KeeperNavigableWidget::loadPage(int index)
{
    if (index < 0 || index >= ui->pageStack->count()) {
        return;
    }

    ui->pageStack->setCurrentIndex(index);
    m_currentIndex = index;
    emitPageLoaded(index, titleFor(index), {});
}

void KeeperNavigableWidget::retranslateUi()
{
    ui->retranslateUi(this);
    loadPage(m_currentIndex);
}

QString KeeperNavigableWidget::titleFor(int index) const
{
    switch (index) {
    case 0:
        return tr("Enclosures");
    case 1:
        return tr("Animals");
    case 2:
        return tr("Feeding");
    default:
        return {};
    }
}
