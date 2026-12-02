#include "MainWidget.hpp"
#include "ui_VetMainWidget.h"

#include <QMessageBox>

#include "Pages/EventsPage.hpp"
#include "Pages/HistoryPage.hpp"
#include "Pages/RegistrationPage.hpp"

VetMainWidget::VetMainWidget(VetSession *session, QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::VetMainWidget>())
    , m_session(session)
{
    ui->setupUi(this);

    connectPages();
    goPage(m_eventsPage);

    connect(ui->backButton, &QPushButton::clicked, this, &VetMainWidget::goBack);

    connect(m_session, &VetSession::globalLayerChanged,
            this, &VetMainWidget::onGlobalLayer);
    connect(m_session, &VetSession::medEventLayerChanged,
            this, &VetMainWidget::onMedEventLayer);
    connect(m_session, &Session::errorOccurred,
            this, [this](const QString &message) {
                QMessageBox::critical(this, tr("Data Error"), message);
            });
    connect(m_session, &VetSession::medEventRecorded,
            this, &VetMainWidget::goBack);

    m_session->refreshGlobal();
}

VetMainWidget::~VetMainWidget() = default;

void VetMainWidget::connectPages()
{
    m_eventsPage = new EventsPage(ui->pageStack);
    m_registrationPage = new RegistrationPage(ui->pageStack);
    m_historyPage = new HistoryPage(ui->pageStack);

    ui->pageStack->addWidget(m_eventsPage);
    ui->pageStack->addWidget(m_registrationPage);
    ui->pageStack->addWidget(m_historyPage);

    connect(m_eventsPage, &EventsPage::eventSelected,
            this, &VetMainWidget::onEventSelected);
    connect(m_registrationPage, &RegistrationPage::resultSubmitted,
            this, &VetMainWidget::onResultSubmitted);
    connect(m_registrationPage, &RegistrationPage::historyRequested,
            this, &VetMainWidget::onHistoryRequested);
}

void VetMainWidget::onGlobalLayer(const VetSession::GlobalLayerState &state)
{
    if (std::holds_alternative<LayerUnavailable>(state)) {
        m_events.clear();
        m_eventsPage->setUnavailable();
        m_registrationPage->setUnavailable();
        m_historyPage->setUnavailable();
        return;
    }
    if (const auto *layer = std::get_if<VetSession::GlobalLayer>(&state)) {
        m_events.clear();
        for (const MedEvent &event : layer->events) {
            m_events.append({
                static_cast<int>(event.id.value),
                static_cast<int>(event.animalId.value),
                medEventTypeName(event.type),
                event.nickname,
                QDateTime(event.date, QTime()),
                event.species,
                event.age
            });
        }
        m_eventsPage->setEvents(m_events);
    }
}

void VetMainWidget::onMedEventLayer(const VetSession::MedEventLayerState &state)
{
    if (std::holds_alternative<LayerUnavailable>(state)) {
        m_registrationPage->setUnavailable();
        m_historyPage->setUnavailable();
        return;
    }
    if (const auto *layer = std::get_if<VetSession::MedEventLayer>(&state)) {
        m_registrationPage->setEvent({
            static_cast<int>(layer->event.id.value),
            static_cast<int>(layer->event.animalId.value),
            medEventTypeName(layer->event.type),
            layer->event.nickname,
            QDateTime(layer->event.date, QTime()),
            layer->event.species,
            layer->event.age
        });
        m_registrationPage->setAnimal({
            static_cast<int>(layer->animal.id.value),
            static_cast<int>(layer->animal.enclosureId.value),
            layer->animal.species,
            layer->animal.nickname,
            layer->animal.gender,
            layer->animal.age,
            layer->animal.hoursSinceFed,
            static_cast<int>(layer->animal.rationId.value)
        });
        m_historyPage->setAnimalName(layer->animal.nickname.isEmpty()
            ? layer->animal.species : layer->animal.nickname);

        QList<VetData::MedicalHistoryEntry> history;
        for (const MedHistoryEntry &entry : layer->history.entries) {
            history.append({
                QDateTime(entry.date, QTime()),
                medEventTypeName(entry.type),
                entry.result
            });
        }
        m_historyPage->setHistory(history);
    }
}

void VetMainWidget::onEventSelected(int eventId)
{
    for (const VetData::MedicalEventInfo &event : m_events) {
        if (event.id == eventId) {
            m_session->selectMedEvent(MedEventId{static_cast<std::uint64_t>(eventId)});
            goPage(m_registrationPage);
            return;
        }
    }
}

void VetMainWidget::onResultSubmitted(int eventId, const QString &result)
{
    m_session->recordMedEvent(MedEventId{static_cast<std::uint64_t>(eventId)}, result);
}

void VetMainWidget::onHistoryRequested(int)
{
    goPage(m_historyPage);
}

void VetMainWidget::goPage(QWidget *page)
{
    ui->pageStack->setCurrentWidget(page);

    const bool canGoBack = ui->pageStack->currentIndex() > 0;
    ui->backButton->setVisible(canGoBack);
    ui->topBar->setVisible(canGoBack);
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
