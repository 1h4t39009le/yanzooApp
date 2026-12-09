#include "MainWidget.hpp"
#include "ui_MainWidget.h"

#include <variant>

#include "KeeperData.hpp"
#include "Pages/AnimalsPage.hpp"
#include "Pages/EnclosurePage.hpp"
#include "Pages/FeedingPage.hpp"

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

//Session

	connect(m_session, &KeeperSession::globalLayerChanged,
            this, &KeeperMainWidget::onGlobalLayer);
    connect(m_session, &KeeperSession::enclosureLayerChanged,
            this, &KeeperMainWidget::onEnclosureLayer);
    connect(m_session, &KeeperSession::animalLayerChanged,
            this, &KeeperMainWidget::onAnimalLayer);
//Page children
    connect(ui->enclosurePage, &EnclosurePage::enclosureSelected,
            this, &KeeperMainWidget::onEnclosureSelected);
    connect(ui->animalsPage, &AnimalsPage::animalSelected,
            this, &KeeperMainWidget::onAnimalSelected);
    connect(ui->feedingPage, &FeedingPage::feedingRequested,
            this, &KeeperMainWidget::onFeedingRequested);
//Ui elements
    connect(ui->backButton, &QPushButton::clicked, this, &KeeperMainWidget::goBack);

	goPage(ui->enclosurePage);
}

KeeperMainWidget::~KeeperMainWidget() = default;

void KeeperMainWidget::onGlobalLayer(const KeeperSession::GlobalLoader::State &state)
{
    if (const auto *layer = std::get_if<KeeperSession::GlobalLayer>(&state)) {
        QList<KeeperData::EnclosureInfo> items;
        items.reserve(layer->enclosures.size());
        for (const Enclosure &enclosure : layer->enclosures) {
            items.append(parseEnclosure(enclosure));
        }
        ui->enclosurePage->setEnclosures(items);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        ui->enclosurePage->setUnavailable();
    }
}

void KeeperMainWidget::onEnclosureLayer(const KeeperSession::EnclosureLoader::State &state)
{
    if (const auto *layer = std::get_if<KeeperSession::EnclosureLayer>(&state)) {
        QList<KeeperData::AnimalInfo> items;
        items.reserve(layer->animals.size());
        for (const Animal &animal : layer->animals) {
            items.append(parseAnimal(animal));
        }
        ui->animalsPage->setAnimals(items);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        ui->animalsPage->setUnavailable();
    }
}

void KeeperMainWidget::onAnimalLayer(const KeeperSession::AnimalLoader::State &state)
{
    if (const auto *layer = std::get_if<KeeperSession::AnimalLayer>(&state)) {
        QList<KeeperData::RationIngredient> ingredients;
        ingredients.reserve(layer->ration.ingredients.size());
        for (const RationIngredient &item : layer->ration.ingredients) {
            ingredients.append(parseRationIngredient(item));
        }

        ui->feedingPage->setAnimalDetails(
            parseAnimalDetails(layer->animal, layer->ration), ingredients);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        ui->feedingPage->setUnavailable();
    }
}

void KeeperMainWidget::onEnclosureSelected(int enclosureId)
{
    m_session->selectEnclosure(EnclosureId{static_cast<std::uint64_t>(enclosureId)});
    goPage(ui->animalsPage);
}

void KeeperMainWidget::onAnimalSelected(int animalId)
{
    m_session->selectAnimal(AnimalId{static_cast<std::uint64_t>(animalId)});
    goPage(ui->feedingPage);
}

void KeeperMainWidget::onFeedingRequested(int animalId, const QString &notes)
{
    m_session->registerFeeding(AnimalId{static_cast<std::uint64_t>(animalId)}, notes);
    goBack();
}

void KeeperMainWidget::goPage(QWidget *page)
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

void KeeperMainWidget::goBack()
{
    const int index = ui->pageStack->currentIndex();
    if (index > 0) {
        goPage(ui->pageStack->widget(index - 1));
    }
}

void KeeperMainWidget::retranslateUi()
{
    ui->retranslateUi(this);
}
