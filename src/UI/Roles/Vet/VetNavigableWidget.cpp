#include "VetNavigableWidget.hpp"
#include "ui_VetNavigableWidget.h"

#include "Pages/EventsPage.hpp"
#include "Pages/HistoryPage.hpp"
#include "Pages/RegistrationPage.hpp"

VetNavigableWidget::VetNavigableWidget(QWidget* parent)
    : NavigableWidget(parent)
    , ui(std::make_unique<Ui::VetNavigableWidget>())
{
    ui->setupUi(this);
}

VetNavigableWidget::~VetNavigableWidget() = default;

EventsPage* VetNavigableWidget::eventsPage() const
{
    return ui->eventsPage;
}

RegistrationPage* VetNavigableWidget::registrationPage() const
{
    return ui->registrationPage;
}

HistoryPage* VetNavigableWidget::historyPage() const
{
    return ui->historyPage;
}

void VetNavigableWidget::loadPage(int index)
{
    if (index < 0 || index >= ui->pageStack->count()) {
        return;
    }

    ui->pageStack->setCurrentIndex(index);
    m_currentIndex = index;
    emitPageLoaded(index, titleFor(index), {});
}

void VetNavigableWidget::retranslateUi()
{
    ui->retranslateUi(this);
    loadPage(m_currentIndex);
}

QString VetNavigableWidget::titleFor(int index) const
{
    switch (index) {
    case 0:
        return tr("Events");
    case 1:
        return tr("Registration");
    case 2:
        return tr("History");
    default:
        return {};
    }
}
