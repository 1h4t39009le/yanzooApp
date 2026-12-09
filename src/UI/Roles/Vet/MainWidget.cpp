#include "MainWidget.hpp"
#include "ui_VetMainWidget.h"

#include <variant>

#include "VetData.hpp"
#include "Pages/EventsPage.hpp"
#include "Pages/HistoryPage.hpp"
#include "Pages/RegistrationPage.hpp"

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

//Session

	connect(m_session, &VetSession::globalLayerChanged,
            this, &VetMainWidget::onGlobalLayer);
    connect(m_session, &VetSession::medEventLayerChanged,
            this, &VetMainWidget::onMedEventLayer);
    connect(m_session, &VetSession::medEventRecorded,
            this, &VetMainWidget::goBack);
//Page children
    connect(ui->eventsPage, &EventsPage::eventSelected,
            this, &VetMainWidget::onEventSelected);
    connect(ui->registrationPage, &RegistrationPage::resultSubmitted,
            this, &VetMainWidget::onResultSubmitted);
    connect(ui->registrationPage, &RegistrationPage::historyRequested,
            this, &VetMainWidget::onHistoryRequested);
//Ui elements
    connect(ui->backButton, &QPushButton::clicked, this, &VetMainWidget::goBack);

	goPage(ui->eventsPage);
}

VetMainWidget::~VetMainWidget() = default;

void VetMainWidget::onGlobalLayer(const VetSession::GlobalLoader::State &state)
{
    if (const auto *layer = std::get_if<VetSession::GlobalLayer>(&state)) {
        QList<VetData::MedicalEventInfo> events;
        events.reserve(layer->events.size());
        for (const MedEvent &event : layer->events) {
            events.append(parseMedEvent(event));
        }
        ui->eventsPage->setEvents(events);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        ui->eventsPage->setUnavailable();
    }
}

void VetMainWidget::onMedEventLayer(const VetSession::MedEventLoader::State &state)
{
    if (const auto *layer = std::get_if<VetSession::MedEventLayer>(&state)) {
		//MedEvent
        ui->registrationPage->setEvent(parseMedEvent(layer->event));
		//Animal
        ui->registrationPage->setAnimal(parseAnimal(layer->animal));
		//History
        QList<VetData::MedicalHistoryEntry> history;
        history.reserve(layer->history.entries.size());
        for (const MedHistoryEntry &entry : layer->history.entries) {
            history.append(parseMedHistoryEntry(entry));
        }
        ui->historyPage->setHistory(history);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        ui->registrationPage->setUnavailable();
        ui->historyPage->setUnavailable();
    }
}

void VetMainWidget::onEventSelected(int eventId)
{
    m_session->selectMedEvent(MedEventId{static_cast<std::uint64_t>(eventId)});
    goPage(ui->registrationPage);
}

void VetMainWidget::onResultSubmitted(int eventId, const QString &result)
{
    m_session->recordMedEvent(MedEventId{static_cast<std::uint64_t>(eventId)}, result);
}

void VetMainWidget::onHistoryRequested(int)
{
    goPage(ui->historyPage);
}

void VetMainWidget::goPage(QWidget *page)
{
    if (!page) {
        return;
    }

    ui->pageStack->setCurrentWidget(page);

    const int current = ui->pageStack->currentIndex();
    const bool canGoBack = current > 0;
    ui->backButton->setVisible(canGoBack);
    ui->topBar->setVisible(canGoBack);

    if (current == 0) {
        m_session->refreshGlobal();
    }
}

void VetMainWidget::goBack()
{
    const int index = ui->pageStack->currentIndex();
    if (index > 0) {
        goPage(ui->pageStack->widget(index - 1));
    }
}

void VetMainWidget::retranslateUi()
{
    ui->retranslateUi(this);
}
