#include "MainWidget.hpp"

#include <QVBoxLayout>
#include <variant>

#include "Common/UIHelpers.hpp"
#include "Pages/EventsPage.hpp"
#include "Pages/HistoryPage.hpp"
#include "Pages/RegistrationPage.hpp"
#include "VetData.hpp"
#include "VetNavigableWidget.hpp"
#include "Widgets/NavigableWidget.hpp"
#include "Widgets/NavigationWidget.hpp"

namespace {

VetData::MedicalEventInfo parseMedEvent(const MedEvent &event)
{
    return {static_cast<int>(event.id.value),
            static_cast<int>(event.animalId.value),
            medEventTypeName(event.type),
            event.nickname,
            event.date,
            event.species,
            event.age};
}

VetData::AnimalInfo parseAnimal(const Animal &animal)
{
    return {static_cast<int>(animal.id.value),
            static_cast<int>(animal.enclosureId.value),
            animal.species,
            animal.nickname,
            animal.gender,
            animal.age,
            animal.hoursSinceFed,
            static_cast<int>(animal.rationId.value)};
}

VetData::MedicalHistoryEntry parseMedHistoryEntry(const MedHistoryEntry &entry)
{
    return {entry.date,
            medEventTypeName(entry.type),
            entry.result};
}

} // namespace

VetMainWidget::VetMainWidget(VetSession *session, QWidget *parent)
    : TrWidget(parent)
    , m_session(session)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    m_navigable = new VetNavigableWidget();
    m_navigation = new NavigationWidget(m_navigable, this);
    layout->addWidget(m_navigation);

    m_eventsPage = m_navigable->eventsPage();
    m_registrationPage = m_navigable->registrationPage();
    m_historyPage = m_navigable->historyPage();

//Session

	connect(m_session, &VetSession::globalLayerChanged,
            this, &VetMainWidget::onGlobalLayer);
    connect(m_session, &VetSession::medEventLayerChanged,
            this, &VetMainWidget::onMedEventLayer);
    connect(m_session, &VetSession::medEventRecorded,
            m_navigation, &NavigationWidget::goBack);
//Page children
    connect(m_eventsPage, &EventsPage::eventSelected,
            this, &VetMainWidget::onEventSelected);
    connect(m_registrationPage, &RegistrationPage::resultSubmitted,
            this, &VetMainWidget::onResultSubmitted);
    connect(m_registrationPage, &RegistrationPage::historyRequested,
            this, &VetMainWidget::onHistoryRequested);

//Navigation
    connect(m_navigable, &NavigableWidget::pageLoaded,
            this, &VetMainWidget::onPageLoaded);

	m_navigable->requestPage(0);
}

VetMainWidget::~VetMainWidget() = default;

void VetMainWidget::onGlobalLayer(const VetSession::GlobalLoader::State &state)
{
    if (const auto *layer = std::get_if<VetSession::GlobalLayer>(&state)) {
        QList<VetData::MedicalEventInfo> events;
        UiHelpers::fillParsed(events, layer->events, parseMedEvent);
        m_eventsPage->setEvents(events);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        m_eventsPage->setUnavailable();
    }
}

void VetMainWidget::onMedEventLayer(const VetSession::MedEventLoader::State &state)
{
    if (const auto *layer = std::get_if<VetSession::MedEventLayer>(&state)) {
		//MedEvent
        m_registrationPage->setEvent(parseMedEvent(layer->event));
		//Animal
        m_registrationPage->setAnimal(parseAnimal(layer->animal));
		//History
        QList<VetData::MedicalHistoryEntry> history;
        UiHelpers::fillParsed(history, layer->history.entries, parseMedHistoryEntry);
        m_historyPage->setHistory(history);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        m_registrationPage->setUnavailable();
        m_historyPage->setUnavailable();
    }
}

void VetMainWidget::onEventSelected(int eventId)
{
    m_session->selectMedEvent(MedEventId{static_cast<std::uint64_t>(eventId)});
    m_navigable->requestPage(1);
}

void VetMainWidget::onResultSubmitted(int eventId, const QString &result)
{
    m_session->recordMedEvent(MedEventId{static_cast<std::uint64_t>(eventId)}, result);
}

void VetMainWidget::onHistoryRequested(int)
{
    m_navigable->requestPage(2);
}

void VetMainWidget::onPageLoaded(int index)
{
    if (index == 0) {
        m_session->refreshGlobal();
    }
}

void VetMainWidget::retranslateUi()
{
    // Переводом занимаются NavigationWidget и VetNavigableWidget.
}
