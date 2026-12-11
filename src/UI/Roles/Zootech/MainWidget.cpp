#include "MainWidget.hpp"
#include "ui_ZootechMainWidget.h"

#include <QDateTime>
#include <QDialog>
#include <cstdint>
#include <variant>

#include "Common/UIHelpers.hpp"
#include "Forms/ZootechActionForms.hpp"
#include "Pages/AnimalsPage.hpp"
#include "Pages/EnclosurePage.hpp"
#include "Pages/ZootechAnimalPage.hpp"
#include "Widgets/ActionDialog.hpp"
#include "Widgets/NavigationWidget.hpp"
#include "ZootechData.hpp"

namespace {

ZootechData::EnclosureInfo parseEnclosure(const Enclosure& enclosure)
{
    return {static_cast<int>(enclosure.id.value),
            enclosure.name,
            enclosure.animalCount,
            enclosure.capacity};
}

ZootechData::AnimalInfo parseAnimal(const Animal& animal)
{
    return {static_cast<int>(animal.id.value),
            static_cast<int>(animal.enclosureId.value),
            animal.species,
            animal.nickname,
            animal.gender,
            animal.age,
            static_cast<int>(animal.rationId.value)};
}

ZootechData::RationInfo parseRation(const Ration& ration)
{
    return {static_cast<int>(ration.id.value), ration.name, ration.frequency};
}

ZootechData::RationIngredient parseRationIngredient(const RationIngredient& item)
{
    return {item.name, item.amount, item.unit};
}

ZootechData::FeedingEntryInfo parseFeedingEntry(const FeedingEntry& entry)
{
    return {entry.date, entry.notes};
}

ZootechData::AnimalDetails parseAnimalDetails(const Animal& animal, const Ration& ration)
{
    return {parseAnimal(animal), ration.frequency, ration.name};
}

} // namespace

ZootechMainWidget::ZootechMainWidget(ZootechSession* session, QWidget* parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::ZootechMainWidget>())
    , m_session(session)
{
    ui->setupUi(this);

    m_enclosurePage = new ZootechEnclosurePage(ui->navigationWidget);
    m_animalsPage = new ZootechAnimalsPage(ui->navigationWidget);
    m_animalPage = new ZootechAnimalPage(ui->navigationWidget);
    ui->navigationWidget->addPage(m_enclosurePage);
    ui->navigationWidget->addPage(m_animalsPage);
    ui->navigationWidget->addPage(m_animalPage);

    m_actionDialog = new ActionDialog(this);
    connect(m_actionDialog, &QDialog::accepted,
            this, &ZootechMainWidget::onDialogAccepted);
    connect(m_actionDialog, &QDialog::rejected,
            this, [this] { m_activeForm = ActiveForm::None; });

    // Session
    connect(m_session, &ZootechSession::globalLayerChanged,
            this, &ZootechMainWidget::onGlobalLayer);
    connect(m_session, &ZootechSession::enclosureLayerChanged,
            this, &ZootechMainWidget::onEnclosureLayer);
    connect(m_session, &ZootechSession::animalLayerChanged,
            this, &ZootechMainWidget::onAnimalLayer);
    connect(m_session, &ZootechSession::animalRationAssignmentLayerChanged,
            this, &ZootechMainWidget::onRationAssignmentLayer);
    connect(m_session, &ZootechSession::animalMovementLayerChanged,
            this, &ZootechMainWidget::onMovementLayer);
    connect(m_session, &ZootechSession::animalMedEventAssignmentLayerChanged,
            this, &ZootechMainWidget::onMedEventAssignmentLayer);
    connect(m_session, &ZootechSession::regAdmissionLayerChanged,
            this, &ZootechMainWidget::onRegAdmissionLayer);
    connect(m_session, &ZootechSession::exitRegistered,
            ui->navigationWidget, &NavigationWidget::goBack);

    // Page children
    connect(m_enclosurePage, &ZootechEnclosurePage::enclosureSelected,
            this, &ZootechMainWidget::onEnclosureSelected);
    connect(m_enclosurePage, &ZootechEnclosurePage::admissionRegistrationRequested,
            this, &ZootechMainWidget::onAdmissionRegistrationRequested);
    connect(m_enclosurePage, &ZootechEnclosurePage::enclosureRegistrationRequested,
            this, &ZootechMainWidget::onEnclosureRegistrationRequested);
    connect(m_enclosurePage, &ZootechEnclosurePage::rationRegistrationRequested,
            this, &ZootechMainWidget::onRationRegistrationRequested);
    connect(m_animalsPage, &ZootechAnimalsPage::animalSelected,
            this, &ZootechMainWidget::onAnimalSelected);
    connect(m_animalPage, &ZootechAnimalPage::rationChangeRequested,
            this, &ZootechMainWidget::onRationChangeRequested);
    connect(m_animalPage, &ZootechAnimalPage::movementRequested,
            this, &ZootechMainWidget::onMovementRequested);
    connect(m_animalPage, &ZootechAnimalPage::exitRequested,
            this, &ZootechMainWidget::onExitRequested);
    connect(m_animalPage, &ZootechAnimalPage::medEventAssignmentRequested,
            this, &ZootechMainWidget::onMedEventAssignmentRequested);

    // Navigation
    connect(ui->navigationWidget, &NavigationWidget::pageChanged,
            this, &ZootechMainWidget::onPageChanged);

    ui->navigationWidget->goPage(m_enclosurePage);
}

ZootechMainWidget::~ZootechMainWidget() = default;

void ZootechMainWidget::onGlobalLayer(const ZootechSession::GlobalLoader::State& state)
{
    if (const auto* layer = std::get_if<ZootechSession::GlobalLayer>(&state)) {
        QList<ZootechData::EnclosureInfo> items;
        UiHelpers::fillParsed(items, layer->enclosures, parseEnclosure);
        m_enclosurePage->setEnclosures(items);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        m_enclosurePage->setUnavailable();
    }
}

void ZootechMainWidget::onEnclosureLayer(const ZootechSession::EnclosureLoader::State& state)
{
    if (const auto* layer = std::get_if<ZootechSession::EnclosureLayer>(&state)) {
        QList<ZootechData::AnimalInfo> items;
        UiHelpers::fillParsed(items, layer->animals, parseAnimal);
        m_animalsPage->setAnimals(items);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        m_animalsPage->setUnavailable();
    }
}

void ZootechMainWidget::onAnimalLayer(const ZootechSession::AnimalLoader::State& state)
{
    if (const auto* layer = std::get_if<ZootechSession::AnimalLayer>(&state)) {
        QList<ZootechData::RationIngredient> ingredients;
        UiHelpers::fillParsed(ingredients, layer->ration.ingredients, parseRationIngredient);

        QList<ZootechData::FeedingEntryInfo> history;
        UiHelpers::fillParsed(history, layer->history.entries, parseFeedingEntry);

        m_selectedEnclosureId = static_cast<int>(layer->animal.enclosureId.value);
        m_animalPage->setAnimalDetails(
            parseAnimalDetails(layer->animal, layer->ration), ingredients);
        m_animalPage->setHistory(history);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        m_animalPage->setUnavailable();
    }
}

void ZootechMainWidget::onRationAssignmentLayer(
    const ZootechSession::RationAssignmentLoader::State& state)
{
    if (const auto* layer =
            std::get_if<ZootechSession::AnimalRationAssignmentLayer>(&state)) {
        UiHelpers::fillParsed(m_availableRations, layer->availableRations, parseRation);

        if (m_activeForm == ActiveForm::Ration) {
            if (auto* form = qobject_cast<ZootechRationForm*>(m_actionDialog->form())) {
                form->setRations(m_availableRations);
            }
            m_actionDialog->exec();
        }
    }
}

void ZootechMainWidget::onMovementLayer(
    const ZootechSession::AnimalMovementLoader::State& state)
{
    if (const auto* layer = std::get_if<ZootechSession::AnimalMovementLayer>(&state)) {
        // Перемещение в тот же вольер запрещено CHECK(from_enclosure_id <> to_enclosure_id).
        UiHelpers::fillParsed(m_availableEnclosures, layer->availableEnclosures, parseEnclosure,
                   [this](const Enclosure& enclosure) {
                       return static_cast<int>(enclosure.id.value) != m_selectedEnclosureId;
                   });

        if (m_activeForm == ActiveForm::Move) {
            if (auto* form = qobject_cast<ZootechMoveForm*>(m_actionDialog->form())) {
                form->setEnclosures(m_availableEnclosures);
            }
            m_actionDialog->exec();
        }
    }
}

void ZootechMainWidget::onMedEventAssignmentLayer(
    const ZootechSession::MedEventAssignmentLoader::State& state)
{
    if (const auto* layer =
            std::get_if<ZootechSession::AnimalMedEventAssignmentLayer>(&state)) {
        m_availableVets = layer->availableVets;

        if (m_activeForm == ActiveForm::MedEvent) {
            if (auto* form = qobject_cast<ZootechMedEventForm*>(m_actionDialog->form())) {
                form->setVets(m_availableVets);
            }
            m_actionDialog->exec();
        }
    }
}

void ZootechMainWidget::onRegAdmissionLayer(
    const ZootechSession::RegAdmissionLoader::State& state)
{
    if (const auto* layer = std::get_if<ZootechSession::RegAdmissionLayer>(&state)) {
        UiHelpers::fillParsed(m_availableEnclosures, layer->availableEnclosures, parseEnclosure);
        UiHelpers::fillParsed(m_availableRations, layer->availableRations, parseRation);

        if (m_activeForm == ActiveForm::Admission) {
            if (auto* form = qobject_cast<ZootechAdmissionForm*>(m_actionDialog->form())) {
                form->setEnclosures(m_availableEnclosures);
                form->setRations(m_availableRations);
            }
            m_actionDialog->exec();
        }
    }
}

void ZootechMainWidget::onEnclosureSelected(int enclosureId)
{
    m_session->selectEnclosure(EnclosureId{static_cast<std::uint64_t>(enclosureId)});
    ui->navigationWidget->goPage(m_animalsPage);
}

void ZootechMainWidget::onAnimalSelected(int animalId)
{
    m_selectedAnimalId = animalId;
    m_session->selectAnimal(AnimalId{static_cast<std::uint64_t>(animalId)});
    ui->navigationWidget->goPage(m_animalPage);
}

void ZootechMainWidget::onRationChangeRequested()
{
    m_activeForm = ActiveForm::Ration;
    auto* form = new ZootechRationForm(m_actionDialog);
    form->setRations(m_availableRations);
    m_actionDialog->setActionForm(form); // пока скрыт, ждём слой

    m_session->openRationAssignment(
        AnimalId{static_cast<std::uint64_t>(m_selectedAnimalId)});
}

void ZootechMainWidget::onMovementRequested()
{
    m_activeForm = ActiveForm::Move;
    auto* form = new ZootechMoveForm(m_actionDialog);
    form->setEnclosures(m_availableEnclosures);
    m_actionDialog->setActionForm(form);

    m_session->openMovementAssignment(
        AnimalId{static_cast<std::uint64_t>(m_selectedAnimalId)});
}

void ZootechMainWidget::onExitRequested()
{
    showExitDialog();
}

void ZootechMainWidget::onAdmissionRegistrationRequested()
{
    m_activeForm = ActiveForm::Admission;
    auto* form = new ZootechAdmissionForm(m_actionDialog);
    form->setEnclosures(m_availableEnclosures);
    form->setRations(m_availableRations);
    m_actionDialog->setActionForm(form);

    m_session->refreshRegAdmission();
}

void ZootechMainWidget::onEnclosureRegistrationRequested()
{
    showEnclosureDialog();
}

void ZootechMainWidget::onRationRegistrationRequested()
{
    showRationRegistrationDialog();
}

void ZootechMainWidget::onMedEventAssignmentRequested()
{
    m_activeForm = ActiveForm::MedEvent;
    auto* form = new ZootechMedEventForm(m_actionDialog);
    form->setVets(m_availableVets);
    m_actionDialog->setActionForm(form);

    m_session->openMedEventAssignment(
        AnimalId{static_cast<std::uint64_t>(m_selectedAnimalId)});
}

void ZootechMainWidget::showExitDialog()
{
    m_activeForm = ActiveForm::Exit;
    m_actionDialog->setActionForm(new ZootechExitForm(m_actionDialog));
    m_actionDialog->exec();
}

void ZootechMainWidget::showEnclosureDialog()
{
    m_activeForm = ActiveForm::EnclosureReg;
    m_actionDialog->setActionForm(new ZootechEnclosureForm(m_actionDialog));
    m_actionDialog->exec();
}

void ZootechMainWidget::showRationRegistrationDialog()
{
    m_activeForm = ActiveForm::RationReg;
    m_actionDialog->setActionForm(new ZootechRationRegistrationForm(m_actionDialog));
    m_actionDialog->exec();
}

void ZootechMainWidget::onDialogAccepted()
{
    switch (m_activeForm) {
    case ActiveForm::Ration: {
        auto* form = qobject_cast<ZootechRationForm*>(m_actionDialog->form());
        if (form && form->selectedRationId() != 0) {
            m_session->assignRation(
                AnimalId{static_cast<std::uint64_t>(m_selectedAnimalId)},
                RationId{static_cast<std::uint64_t>(form->selectedRationId())});
        }
        break;
    }
    case ActiveForm::Move: {
        auto* form = qobject_cast<ZootechMoveForm*>(m_actionDialog->form());
        if (form && form->selectedEnclosureId() != 0) {
            // Вольер «откуда» и время определяет БД, UI передаёт только «куда».
            m_session->registerMovement(
                AnimalId{static_cast<std::uint64_t>(m_selectedAnimalId)},
                EnclosureId{static_cast<std::uint64_t>(form->selectedEnclosureId())});
        }
        break;
    }
    case ActiveForm::Exit:
        // Дата выбытия определяется БД, UI больше её не запрашивает.
        m_session->registerExit(
            AnimalId{static_cast<std::uint64_t>(m_selectedAnimalId)});
        break;
    case ActiveForm::Admission: {
        auto* form = qobject_cast<ZootechAdmissionForm*>(m_actionDialog->form());
        if (form && form->enclosureId() != 0 && form->rationId() != 0) {
            // Дата поступления определяется БД (GETDATE() в процедуре).
            m_session->registerAdmission(
                form->nickname(), form->species(), form->gender(), form->birthDate(),
                EnclosureId{static_cast<std::uint64_t>(form->enclosureId())},
                RationId{static_cast<std::uint64_t>(form->rationId())});
        }
        break;
    }
    case ActiveForm::EnclosureReg: {
        auto* form = qobject_cast<ZootechEnclosureForm*>(m_actionDialog->form());
        if (form) {
            m_session->registerEnclosure(form->name(), form->type(), form->capacity());
        }
        break;
    }
    case ActiveForm::RationReg: {
        auto* form = qobject_cast<ZootechRationRegistrationForm*>(m_actionDialog->form());
        if (form) {
            QList<RationIngredient> ingredients;
            UiHelpers::fillParsed(ingredients, form->ingredients(),
                                  [](const ZootechData::RationIngredient& item) {
                                      return RationIngredient{item.name, item.amount, item.unit};
                                  });
            m_session->registerRation(form->name(), form->frequency(), ingredients);
        }
        break;
    }
    case ActiveForm::MedEvent: {
        auto* form = qobject_cast<ZootechMedEventForm*>(m_actionDialog->form());
        if (form && form->vetId().value != 0) {
            // Дата определяется БД, в UI её нет.
            m_session->assignMedEvent(
                AnimalId{static_cast<std::uint64_t>(m_selectedAnimalId)},
                form->vetId(), form->type(), QDateTime::currentDateTime());
        }
        break;
    }
    case ActiveForm::None:
        break;
    }

    m_activeForm = ActiveForm::None;
}

void ZootechMainWidget::onPageChanged(QWidget* page)
{
    if (page == m_enclosurePage) {
        ui->navigationWidget->setActions(m_enclosurePage->actions());
        m_session->refreshGlobal();
    } else if (page == m_animalPage) {
        ui->navigationWidget->setActions(m_animalPage->actions());
    } else {
        ui->navigationWidget->setActions({});
    }
}

void ZootechMainWidget::retranslateUi()
{
    ui->retranslateUi(this);
}
