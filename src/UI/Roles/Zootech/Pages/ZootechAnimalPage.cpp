#include "ZootechAnimalPage.hpp"
#include "ui_ZootechAnimalPage.h"

#include <QAction>
#include <QLayoutItem>
#include <QListWidgetItem>
#include <QMenu>

#include "Common/WidgetUpdateGuard.hpp"
#include "Widgets/ListCardDelegate.hpp"
#include "ZootechRationRow.hpp"

ZootechAnimalPage::ZootechAnimalPage(QWidget* parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::ZootechAnimalPage>())
{
    ui->setupUi(this);

    ui->historyList->setItemDelegate(new ListCardDelegate(ui->historyList));

    m_actionsMenu = new QMenu(this);
    connect(ui->actionChangeRation, &QAction::triggered,
            this, &ZootechAnimalPage::rationChangeRequested);
    connect(ui->actionMove, &QAction::triggered,
            this, &ZootechAnimalPage::movementRequested);
    connect(ui->actionSendToRest, &QAction::triggered,
            this, &ZootechAnimalPage::exitRequested);
    connect(ui->actionAssignMedEvent, &QAction::triggered,
            this, &ZootechAnimalPage::medEventAssignmentRequested);

    m_actionsMenu->addAction(ui->actionChangeRation);
    m_actionsMenu->addAction(ui->actionMove);
    m_actionsMenu->addAction(ui->actionSendToRest);
    m_actionsMenu->addAction(ui->actionAssignMedEvent);
    ui->actionsButton->setMenu(m_actionsMenu);

    setUnavailable();
}

ZootechAnimalPage::~ZootechAnimalPage() = default;

void ZootechAnimalPage::setAnimalDetails(
    const ZootechData::AnimalDetails& animal,
    const QList<ZootechData::RationIngredient>& ration)
{
    m_animal = animal;
    m_ration = ration;

    rebuild();
}

void ZootechAnimalPage::setHistory(const QList<ZootechData::FeedingEntryInfo>& history)
{
    m_history = history;
    rebuild();
}

void ZootechAnimalPage::setUnavailable()
{
    m_animal = {};
    m_ration.clear();
    m_history.clear();

    ui->subtitleLabel->clear();
    ui->speciesValue->clear();
    ui->genderValue->clear();
    ui->ageValue->clear();
    ui->rationTitle->clear();
    ui->historyList->clear();

    clearRationRows();
}

void ZootechAnimalPage::retranslateUi()
{
    ui->retranslateUi(this);
    rebuild();
}

void ZootechAnimalPage::rebuild()
{
    ui->subtitleLabel->setText(
        tr("%1 — animal details")
            .arg(m_animal.base.nickname.isEmpty() ? m_animal.base.species
                                                   : m_animal.base.nickname));
    ui->speciesValue->setText(m_animal.base.species);
    ui->genderValue->setText(m_animal.base.gender);
    ui->ageValue->setText(tr("%1 years").arg(m_animal.base.age));
    ui->rationTitle->setText(tr("Ration: %1").arg(m_animal.rationName));

    clearRationRows();
    for (const ZootechData::RationIngredient& ingredient : m_ration) {
        ui->rationLayout->addWidget(new ZootechRationRow(ingredient, ui->rationContainer));
    }

    WidgetUpdateGuard guard(ui->historyList);
    ui->historyList->clear();
    for (const ZootechData::FeedingEntryInfo& entry : m_history) {
        const QString subtitle = tr("%1 — %2")
                                     .arg(entry.date.toString(QStringLiteral("dd.MM.yyyy")),
                                          entry.notes);

        auto* item = new QListWidgetItem();
        item->setData(Qt::DisplayRole, tr("Feeding"));
        item->setData(ListCardDelegate::SubtitleRole, subtitle);
        item->setData(ListCardDelegate::BadgeRole,
                      entry.date.toString(QStringLiteral("HH:mm")));
        ui->historyList->addItem(item);
    }
}

void ZootechAnimalPage::clearRationRows()
{
    while (QLayoutItem* item = ui->rationLayout->takeAt(0)) {
        if (QWidget* widget = item->widget()) {
            delete widget;
        }
        delete item;
    }
}
