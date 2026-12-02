#include "EventsPage.hpp"
#include "ui_EventsPage.h"

#include "Common/WidgetUpdateGuard.hpp"
#include "Widgets/ListCardDelegate.hpp"

#include <QListWidgetItem>

EventsPage::EventsPage(QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::EventsPage>())
{
    ui->setupUi(this);

    ui->eventList->setItemDelegate(new ListCardDelegate(ui->eventList));

    connect(ui->eventList, &QListWidget::itemClicked,
            this, [this](QListWidgetItem *item) {
        if (item) {
            emit eventSelected(item->data(Qt::UserRole).toInt());
        }
    });

    setUnavailable();
}

EventsPage::~EventsPage() = default;

void EventsPage::setEvents(const QList<VetData::MedicalEventInfo> &events)
{
    m_events = events;
    rebuild();
}

void EventsPage::setUnavailable()
{
    m_events.clear();
    ui->eventList->clear();
    ui->eventList->clearSelection();
    ui->eventList->setCurrentRow(-1);
    ui->emptyLabel->setVisible(true);
    ui->eventList->setVisible(false);
}

void EventsPage::showEvent(QShowEvent *event)
{
    TrWidget::showEvent(event);

    // При возврате на страницу выделение сбрасывается.
    ui->eventList->clearSelection();
    ui->eventList->setCurrentRow(-1);
}

void EventsPage::retranslateUi()
{
    ui->retranslateUi(this);
    rebuild();
}

void EventsPage::rebuild()
{
    WidgetUpdateGuard guard(ui->eventList);
    ui->eventList->clear();

    for (const VetData::MedicalEventInfo &event : m_events) {
        // Подписи собираем при отрисовке, чтобы они обновились при смене языка.
        const QString title = tr("%1: %2").arg(event.type, event.nickname);
        const QString subtitle = tr("%1, %2, %3 years")
                                     .arg(event.date.isValid()
                                              ? event.date.toString(QStringLiteral("dd.MM.yyyy"))
                                              : QString())
                                     .arg(event.species)
                                     .arg(event.age);
        auto *item = new QListWidgetItem();
        item->setData(Qt::UserRole, event.id);
        item->setData(Qt::DisplayRole, title);
        item->setData(ListCardDelegate::SubtitleRole, subtitle);
        item->setData(ListCardDelegate::BadgeRole, event.date.toString(QStringLiteral("HH:mm")));
        ui->eventList->addItem(item);
    }

    ui->emptyLabel->setVisible(false);
    ui->eventList->setVisible(true);
}