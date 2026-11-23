#include "MainWidget.hpp"
#include "ui_VetMainWidget.h"

#include "VetData.hpp"
#include "Pages/EventsPage.hpp"
#include "Pages/HistoryPage.hpp"
#include "Pages/RegistrationPage.hpp"

#include <QMessageBox>

namespace {

VetData::MedicalEventInfo toUiEvent(const VetAccessView::MedicalEventInfo &event)
{
    VetData::MedicalEventInfo item;
    item.id = event.eventId;
    item.animalId = event.animalId;
    item.type = event.type;
    item.nickname = event.nickname;
    item.date = event.date;
    item.species = event.species;
    item.age = event.age;
    return item;
}

VetData::AnimalInfo toUiAnimal(const VetAccessView::AnimalInfo &animal)
{
    VetData::AnimalInfo item;
    item.id = animal.id;
    item.enclosureId = animal.enclosureId;
    item.species = animal.species;
    item.nickname = animal.nickname;
    item.gender = animal.gender;
    item.age = animal.age;
    item.hoursSinceFed = animal.hoursSinceFed;
    item.rationId = animal.rationId;
    return item;
}

VetData::MedicalHistoryEntry toUiHistoryEntry(
    const VetAccessView::MedicalHistoryEntry &entry)
{
    VetData::MedicalHistoryEntry item;
    item.animalId = entry.animalId;
    item.date = entry.date;
    item.type = entry.type;
    item.result = entry.result;
    return item;
}

} // namespace

VetMainWidget::VetMainWidget(QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::VetMainWidget>())
{
    ui->setupUi(this);

    setupPages();

    connect(ui->backButton, &QPushButton::clicked, this, &VetMainWidget::goBack);

    updateNavigation();
}

VetMainWidget::~VetMainWidget() = default;

void VetMainWidget::setAccess(VetAccessView *view)
{
    if (m_access == view) {
        return;
    }
    if (m_access) {
        disconnect(m_access, nullptr, this, nullptr);
    }

    m_access = view;

    // Сессия всегда начинается со списка назначенных мероприятий.
    ui->pageStack->setCurrentWidget(m_eventsPage);
    updateNavigation();

    if (!m_access) {
        // Отцепились от Core: не оставляем данные прошлой сессии на экране.
        m_events.clear();
        m_eventsPage->setEvents({});
        m_registrationPage->setEvent({});
        m_registrationPage->setAnimal({});
        m_historyPage->setAnimalName({});
        m_historyPage->setHistory({});
        return;
    }

    connect(m_access, &VetAccessView::assignedMedicalEventsLoaded,
            this, &VetMainWidget::onAssignedMedicalEventsLoaded);
    connect(m_access, &VetAccessView::animalLoaded,
            this, &VetMainWidget::onAnimalLoaded);
    connect(m_access, &VetAccessView::medicalHistoryLoaded,
            this, &VetMainWidget::onMedicalHistoryLoaded);
    connect(m_access, &VetAccessView::errorOccurred,
            this, [this](const QString &message) {
                QMessageBox::critical(this, tr("Data Error"), message);
            });

    // Данные придут обратно синхронно сигналом assignedMedicalEventsLoaded().
    m_access->refreshAssignedMedicalEvents();
}

void VetMainWidget::setupPages()
{
    m_eventsPage = new EventsPage(ui->pageStack);
    m_registrationPage = new RegistrationPage(ui->pageStack);
    m_historyPage = new HistoryPage(ui->pageStack);

    ui->pageStack->addWidget(m_eventsPage);
    ui->pageStack->addWidget(m_registrationPage);
    ui->pageStack->addWidget(m_historyPage);
    ui->pageStack->setCurrentWidget(m_eventsPage);

    connect(m_eventsPage, &EventsPage::eventSelected,
            this, &VetMainWidget::onEventSelected);
    connect(m_registrationPage, &RegistrationPage::resultSubmitted,
            this, &VetMainWidget::onResultSubmitted);
    connect(m_registrationPage, &RegistrationPage::historyRequested,
            this, &VetMainWidget::onHistoryRequested);
}

void VetMainWidget::onAssignedMedicalEventsLoaded(
    const QList<VetAccessView::MedicalEventInfo> &events)
{
    m_events = events;

    // Адаптер Core -> UI: страница не знает про вьюху и работает
    // с собственным представлением данных.
    QList<VetData::MedicalEventInfo> items;
    items.reserve(events.size());
    for (const VetAccessView::MedicalEventInfo &event : events) {
        items.append(toUiEvent(event));
    }

    m_eventsPage->setEvents(items);
}

void VetMainWidget::onEventSelected(int eventId)
{
    if (!m_access) {
        return;
    }

    for (const VetAccessView::MedicalEventInfo &event : m_events) {
        if (event.eventId != eventId) {
            continue;
        }

        m_registrationPage->setEvent(toUiEvent(event));
        m_registrationPage->setAnimal({});
        m_historyPage->setAnimalName({});
        m_historyPage->setHistory({});

        // selectAnimal() синхронно вернёт карточку животного и историю.
        m_access->selectAnimal(event.animalId);
        ui->pageStack->setCurrentWidget(m_registrationPage);
        updateNavigation();
        return;
    }
}

void VetMainWidget::onAnimalLoaded(const VetAccessView::AnimalInfo &animal)
{
    const VetData::AnimalInfo details = toUiAnimal(animal);
    m_registrationPage->setAnimal(details);
    m_historyPage->setAnimalName(details.nickname.isEmpty()
                                     ? details.species
                                     : details.nickname);
}

void VetMainWidget::onMedicalHistoryLoaded(
    int animalId,
    const QList<VetAccessView::MedicalHistoryEntry> &history)
{
    Q_UNUSED(animalId);

    QList<VetData::MedicalHistoryEntry> items;
    items.reserve(history.size());
    for (const VetAccessView::MedicalHistoryEntry &entry : history) {
        items.append(toUiHistoryEntry(entry));
    }

    m_historyPage->setHistory(items);
}

void VetMainWidget::onResultSubmitted(int eventId, const QString &result)
{
    if (!m_access) {
        return;
    }

    m_access->updateMedicalEventResult(eventId, result);
}

void VetMainWidget::onHistoryRequested(int animalId)
{
    if (!m_access) {
        return;
    }

    // История уже загружена вместе с карточкой, но повторный запрос
    // гарантирует актуальные данные после сохранения результата.
    m_access->loadMedicalHistory(animalId);
    ui->pageStack->setCurrentWidget(m_historyPage);
    updateNavigation();
}

void VetMainWidget::goBack()
{
    const int index = ui->pageStack->currentIndex();
    if (index > 0) {
        ui->pageStack->setCurrentIndex(index - 1);
    }

    updateNavigation();
}

void VetMainWidget::updateNavigation()
{
    // На первой странице возвращаться некуда.
    const bool canGoBack = ui->pageStack->currentIndex() > 0;
    ui->backButton->setVisible(canGoBack);
    ui->topBar->setVisible(canGoBack);
}

void VetMainWidget::retranslateUi()
{
    ui->retranslateUi(this);
}
