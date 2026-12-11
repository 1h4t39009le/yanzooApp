#include "MainWidget.hpp"
#include "ui_VetMainWidget.h"

#include <variant>

#include "Common/UIHelpers.hpp"
#include "Pages/EventsPage.hpp"
#include "Pages/HistoryPage.hpp"
#include "Pages/RegistrationPage.hpp"
#include "VetData.hpp"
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
    , ui(std::make_unique<Ui::VetMainWidget>())
    , m_session(session)
{
    ui->setupUi(this);

    m_eventsPage = new EventsPage(ui->navigationWidget);
    m_registrationPage = new RegistrationPage(ui->navigationWidget);
    m_historyPage = new HistoryPage(ui->navigationWidget);
    ui->navigationWidget->addPage(m_eventsPage);
    ui->navigationWidget->addPage(m_registrationPage);
    ui->navigationWidget->addPage(m_historyPage);

//Session

	connect(m_session, &VetSession::globalLayerChanged,
            this, &VetMainWidget::onGlobalLayer);
    connect(m_session, &VetSession::medEventLayerChanged,
            this, &VetMainWidget::onMedEventLayer);
    connect(m_session, &VetSession::medEventRecorded,
            ui->navigationWidget, &NavigationWidget::goBack);
//Page children
    connect(m_eventsPage, &EventsPage::eventSelected,
            this, &VetMainWidget::onEventSelected);
    connect(m_registrationPage, &RegistrationPage::resultSubmitted,
            this, &VetMainWidget::onResultSubmitted);
    connect(m_registrationPage, &RegistrationPage::historyRequested,
            this, &VetMainWidget::onHistoryRequested);

//Navigation
    connect(ui->navigationWidget, &NavigationWidget::pageChanged,
            this, &VetMainWidget::onPageChanged);

	ui->navigationWidget->goPage(m_eventsPage);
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
    ui->navigationWidget->goPage(m_registrationPage);
}

void VetMainWidget::onResultSubmitted(int eventId, const QString &result)
{
    m_session->recordMedEvent(MedEventId{static_cast<std::uint64_t>(eventId)}, result);
}

void VetMainWidget::onHistoryRequested(int)
{
    ui->navigationWidget->goPage(m_historyPage);
}

void VetMainWidget::onPageChanged(QWidget *page)
{
    if (page == m_eventsPage) {
        m_session->refreshGlobal();
    }
}

void VetMainWidget::retranslateUi()
{
    ui->retranslateUi(this);
}
