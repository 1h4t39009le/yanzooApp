#include "MainWidget.hpp"
#include "ui_MainWidget.h"

#include <QMessageBox>
#include <variant>

#include "KeeperData.hpp"
#include "Pages/AnimalsPage.hpp"
#include "Pages/EnclosurePage.hpp"
#include "Pages/FeedingPage.hpp"

KeeperMainWidget::KeeperMainWidget(QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::KeeperMainWidget>())
{
    ui->setupUi(this);

    setupPages();

    connect(ui->backButton, &QPushButton::clicked, this, &KeeperMainWidget::goBack);

    updateNavigation();
}

KeeperMainWidget::~KeeperMainWidget() = default;

void KeeperMainWidget::setSession(KeeperSession *session)
{
    if (m_session == session) {
        return;
    }
    if (m_session) {
        disconnect(m_session, nullptr, this, nullptr);
    }

    m_session = session;

    // Любая сессия начинается со списка вольеров: после signOut() стек не
    // должен оставаться на странице животного или кормления прошлого пользователя.
    ui->pageStack->setCurrentWidget(m_enclosurePage);
    updateNavigation();

    if (!m_session) {
        m_enclosurePage->setEnclosures({});
        m_animalsPage->setAnimals({});
        m_feedingPage->setAnimalDetails({}, {});
        return;
    }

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

    // Обновлённый слой придёт синхронно сигналом globalLayerChanged().
    m_session->refreshGlobal();
}

void KeeperMainWidget::setupPages()
{
    m_enclosurePage = new EnclosurePage(ui->pageStack);
    m_animalsPage = new AnimalsPage(ui->pageStack);
    m_feedingPage = new FeedingPage(ui->pageStack);

    ui->pageStack->addWidget(m_enclosurePage);
    ui->pageStack->addWidget(m_animalsPage);
    ui->pageStack->addWidget(m_feedingPage);
    ui->pageStack->setCurrentWidget(m_enclosurePage);

    connect(m_enclosurePage, &EnclosurePage::enclosureSelected,
            this, &KeeperMainWidget::onEnclosureSelected);
    connect(m_animalsPage, &AnimalsPage::animalSelected,
            this, &KeeperMainWidget::onAnimalSelected);
    connect(m_feedingPage, &FeedingPage::feedingRequested,
            this, &KeeperMainWidget::onFeedingRequested);
}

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
        m_enclosurePage->setEnclosures(items);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        m_enclosurePage->setEnclosures({});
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
        m_animalsPage->setAnimals(items);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        m_animalsPage->setAnimals({});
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
        // v2 больше не присылает fedTodayCount — считаем 0.
        details.fedTodayCount = 0;

        QList<KeeperData::RationIngredient> ingredients;
        ingredients.reserve(layer->ration.ingredients.size());
        for (const RationIngredient &item : layer->ration.ingredients) {
            ingredients.append({item.name,
                                QStringLiteral("%1 %2").arg(item.amount).arg(item.unit)});
        }

        m_feedingPage->setAnimalDetails(details, ingredients);
    } else if (std::holds_alternative<LayerUnavailable>(state)) {
        m_feedingPage->setAnimalDetails({}, {});
    }
}

void KeeperMainWidget::onEnclosureSelected(int enclosureId)
{
    if (!m_session) {
        return;
    }

    m_session->selectEnclosure(EnclosureId{static_cast<std::uint64_t>(enclosureId)});
    ui->pageStack->setCurrentWidget(m_animalsPage);
    updateNavigation();
}

void KeeperMainWidget::onAnimalSelected(int animalId)
{
    if (!m_session) {
        return;
    }

    m_session->selectAnimal(AnimalId{static_cast<std::uint64_t>(animalId)});
    ui->pageStack->setCurrentWidget(m_feedingPage);
    updateNavigation();
}

void KeeperMainWidget::onFeedingRequested(int animalId, const QString &notes)
{
    if (!m_session) {
        return;
    }

    m_session->registerFeeding(AnimalId{static_cast<std::uint64_t>(animalId)}, notes);
    goBack();
}

void KeeperMainWidget::goBack()
{
    const int index = ui->pageStack->currentIndex();
    if (index > 0) {
        ui->pageStack->setCurrentIndex(index - 1);
    }

    updateNavigation();
}

void KeeperMainWidget::updateNavigation()
{
    const bool canGoBack = ui->pageStack->currentIndex() > 0;
    ui->backButton->setVisible(canGoBack);
    ui->topBar->setVisible(canGoBack);
}

void KeeperMainWidget::retranslateUi()
{
    ui->retranslateUi(this);
}
