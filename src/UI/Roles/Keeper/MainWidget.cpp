#include "MainWidget.hpp"
#include "ui_MainWidget.h"

#include <QMessageBox>
#include <variant>

#include "KeeperData.hpp"
#include "Pages/AnimalsPage.hpp"
#include "Pages/EnclosurePage.hpp"
#include "Pages/FeedingPage.hpp"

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
    connect(m_session, &Session::errorOccurred,
            this, [this](const QString &message) {
                QMessageBox::critical(this, tr("Data Error"), message);
            });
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
    m_session->refreshGlobal();
}

KeeperMainWidget::~KeeperMainWidget() = default;

void KeeperMainWidget::onGlobalLayer(const KeeperSession::GlobalLayerState &state)
{
    if (const auto *layer = std::get_if<KeeperSession::GlobalLayer>(&state)) {
        QList<KeeperData::EnclosureInfo> items;
        items.reserve(layer->enclosures.size());
        for (const Enclosure &enclosure : layer->enclosures) {
            items.append({static_cast<int>(enclosure.id.value),
                          enclosure.name,
                          enclosure.animalCount});
        }
        ui->enclosurePage->setEnclosures(items);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        ui->enclosurePage->setEnclosures({});
    }
}

void KeeperMainWidget::onEnclosureLayer(const KeeperSession::EnclosureLayerState &state)
{
    if (const auto *layer = std::get_if<KeeperSession::EnclosureLayer>(&state)) {
        QList<KeeperData::AnimalInfo> items;
        items.reserve(layer->animals.size());
        for (const Animal &animal : layer->animals) {
            items.append({static_cast<int>(animal.id.value),
                          animal.species,
                          animal.nickname,
                          animal.gender,
                          animal.age,
                          animal.hoursSinceFed});
        }
        ui->animalsPage->setAnimals(items);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        ui->animalsPage->setAnimals({});
    }
}

void KeeperMainWidget::onAnimalLayer(const KeeperSession::AnimalLayerState &state)
{
    if (const auto *layer = std::get_if<KeeperSession::AnimalLayer>(&state)) {
        KeeperData::AnimalDetails details;
        details.base = {static_cast<int>(layer->animal.id.value),
                        layer->animal.species,
                        layer->animal.nickname,
                        layer->animal.gender,
                        layer->animal.age,
                        layer->animal.hoursSinceFed};
        details.feedingFrequency = layer->ration.frequency;
        details.rationName = layer->ration.name;

        QList<KeeperData::RationIngredient> ingredients;
        ingredients.reserve(layer->ration.ingredients.size());
        for (const RationIngredient &item : layer->ration.ingredients) {
            ingredients.append({item.name,
                                QStringLiteral("%1 %2").arg(item.amount).arg(item.unit)});
        }

        ui->feedingPage->setAnimalDetails(details, ingredients);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        ui->feedingPage->setAnimalDetails({}, {});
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

    const bool canGoBack = ui->pageStack->currentIndex() > 0;
    ui->backButton->setVisible(canGoBack);
    ui->topBar->setVisible(canGoBack);
}

void KeeperMainWidget::goBack()
{
    goPage(ui->pageStack->widget(ui->pageStack->currentIndex() - 1));
}

void KeeperMainWidget::retranslateUi()
{
    ui->retranslateUi(this);
}
