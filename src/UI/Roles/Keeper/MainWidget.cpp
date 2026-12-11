#include "MainWidget.hpp"
#include "ui_MainWidget.h"

#include <variant>

#include "Common/UIHelpers.hpp"
#include "KeeperData.hpp"
#include "Pages/AnimalsPage.hpp"
#include "Pages/EnclosurePage.hpp"
#include "Pages/FeedingPage.hpp"
#include "Widgets/NavigationWidget.hpp"

namespace {

KeeperData::EnclosureInfo parseEnclosure(const Enclosure &enclosure)
{
    return {static_cast<int>(enclosure.id.value),
            enclosure.name,
            enclosure.animalCount};
}

KeeperData::AnimalInfo parseAnimal(const Animal &animal)
{
    return {static_cast<int>(animal.id.value),
            animal.species,
            animal.nickname,
            animal.gender,
            animal.age,
            animal.hoursSinceFed};
}

KeeperData::RationIngredient parseRationIngredient(const RationIngredient &item)
{
    return {item.name,
            QStringLiteral("%1 %2").arg(item.amount).arg(item.unit)};
}

KeeperData::AnimalDetails parseAnimalDetails(const Animal &animal, const Ration &ration)
{
    return {parseAnimal(animal), ration.frequency, ration.name};
}

} // namespace

KeeperMainWidget::KeeperMainWidget(KeeperSession *session, QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::KeeperMainWidget>())
    , m_session(session)
{
    ui->setupUi(this);

    m_enclosurePage = new EnclosurePage(ui->navigationWidget);
    m_animalsPage = new AnimalsPage(ui->navigationWidget);
    m_feedingPage = new FeedingPage(ui->navigationWidget);
    ui->navigationWidget->addPage(m_enclosurePage);
    ui->navigationWidget->addPage(m_animalsPage);
    ui->navigationWidget->addPage(m_feedingPage);

//Session

	connect(m_session, &KeeperSession::globalLayerChanged,
            this, &KeeperMainWidget::onGlobalLayer);
    connect(m_session, &KeeperSession::enclosureLayerChanged,
            this, &KeeperMainWidget::onEnclosureLayer);
    connect(m_session, &KeeperSession::animalLayerChanged,
            this, &KeeperMainWidget::onAnimalLayer);
//Page children
    connect(m_enclosurePage, &EnclosurePage::enclosureSelected,
            this, &KeeperMainWidget::onEnclosureSelected);
    connect(m_animalsPage, &AnimalsPage::animalSelected,
            this, &KeeperMainWidget::onAnimalSelected);
    connect(m_feedingPage, &FeedingPage::feedingRequested,
            this, &KeeperMainWidget::onFeedingRequested);

//Navigation
    connect(ui->navigationWidget, &NavigationWidget::pageChanged,
            this, &KeeperMainWidget::onPageChanged);

	ui->navigationWidget->goPage(m_enclosurePage);
}

KeeperMainWidget::~KeeperMainWidget() = default;

void KeeperMainWidget::onGlobalLayer(const KeeperSession::GlobalLoader::State &state)
{
    if (const auto *layer = std::get_if<KeeperSession::GlobalLayer>(&state)) {
        QList<KeeperData::EnclosureInfo> items;
        UiHelpers::fillParsed(items, layer->enclosures, parseEnclosure);
        m_enclosurePage->setEnclosures(items);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        m_enclosurePage->setUnavailable();
    }
}

void KeeperMainWidget::onEnclosureLayer(const KeeperSession::EnclosureLoader::State &state)
{
    if (const auto *layer = std::get_if<KeeperSession::EnclosureLayer>(&state)) {
        QList<KeeperData::AnimalInfo> items;
        UiHelpers::fillParsed(items, layer->animals, parseAnimal);
        m_animalsPage->setAnimals(items);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        m_animalsPage->setUnavailable();
    }
}

void KeeperMainWidget::onAnimalLayer(const KeeperSession::AnimalLoader::State &state)
{
    if (const auto *layer = std::get_if<KeeperSession::AnimalLayer>(&state)) {
        QList<KeeperData::RationIngredient> ingredients;
        UiHelpers::fillParsed(ingredients, layer->ration.ingredients, parseRationIngredient);

        m_feedingPage->setAnimalDetails(
            parseAnimalDetails(layer->animal, layer->ration), ingredients);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        m_feedingPage->setUnavailable();
    }
}

void KeeperMainWidget::onEnclosureSelected(int enclosureId)
{
    m_session->selectEnclosure(EnclosureId{static_cast<std::uint64_t>(enclosureId)});
    ui->navigationWidget->goPage(m_animalsPage);
}

void KeeperMainWidget::onAnimalSelected(int animalId)
{
    m_session->selectAnimal(AnimalId{static_cast<std::uint64_t>(animalId)});
    ui->navigationWidget->goPage(m_feedingPage);
}

void KeeperMainWidget::onFeedingRequested(int animalId, const QString &notes)
{
    m_session->registerFeeding(AnimalId{static_cast<std::uint64_t>(animalId)}, notes);
    ui->navigationWidget->goBack();
}

void KeeperMainWidget::onPageChanged(QWidget *page)
{
    if (page == m_enclosurePage) {
        m_session->refreshGlobal();
    }
}

void KeeperMainWidget::retranslateUi()
{
    ui->retranslateUi(this);
}
