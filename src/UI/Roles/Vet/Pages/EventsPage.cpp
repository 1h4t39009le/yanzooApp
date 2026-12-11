#include "EventsPage.hpp"

#include <QVBoxLayout>

#include "Common/UIHelpers.hpp"
#include "Widgets/ListPageWidget.hpp"

EventsPage::EventsPage(QWidget* parent)
    : TrWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    m_list = new ListPageWidget(this);
    root->addWidget(m_list);
    m_list->setEmptyText(emptyText());

    connect(m_list, &ListPageWidget::itemClicked,
            this, &EventsPage::eventSelected);

    setUnavailable();
}

EventsPage::~EventsPage() = default;

void EventsPage::setEvents(const QList<VetData::MedicalEventInfo>& events)
{
    m_events = events;
    rebuild();
}

void EventsPage::setUnavailable()
{
    m_events.clear();
    m_list->setUnavailable();
}

void EventsPage::showEvent(QShowEvent* event)
{
    TrWidget::showEvent(event);
    m_list->clearSelection();
}

void EventsPage::retranslateUi()
{
    m_list->setEmptyText(emptyText());
    rebuild();
}

QString EventsPage::emptyText() const
{
    return tr("No medical events assigned");
}

void EventsPage::rebuild()
{
    QList<ListPageItem> items;
    UiHelpers::fillParsed(items, m_events,
                          [this](const VetData::MedicalEventInfo& event) {
                              return ListPageItem{
                                  event.id,
                                  tr("%1: %2").arg(event.type, event.nickname),
                                  tr("%1, %2, %3 years")
                                      .arg(event.date.toString(QStringLiteral("dd.MM.yyyy")))
                                      .arg(event.species)
                                      .arg(event.age),
                                  event.date.toString(QStringLiteral("HH:mm"))};
                          });
    m_list->setItems(items);
}
