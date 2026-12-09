#include "FeedingPage.hpp"
#include "ui_FeedingPage.h"

#include "RationRow.hpp"

#include <QLayoutItem>

FeedingPage::FeedingPage(QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::FeedingPage>())
{
    ui->setupUi(this);

    connect(ui->feedButton, &QPushButton::clicked,
            this, &FeedingPage::onFeedClicked);

    setUnavailable();
}

FeedingPage::~FeedingPage() = default;

void FeedingPage::setAnimalDetails(const KeeperData::AnimalDetails &animal,
                                   const QList<KeeperData::RationIngredient> &ration)
{
    m_animal = animal;
    m_ration = ration;

    rebuild();
}

void FeedingPage::setUnavailable()
{
    m_animal = {};
    m_ration.clear();

    ui->subtitleLabel->clear();
    ui->statusValue->clear();
    ui->speciesValue->clear();
    ui->genderValue->clear();
    ui->ageValue->clear();
    ui->rationTitle->clear();
    ui->feedButton->setEnabled(false);

    clearRationRows();
}

void FeedingPage::showEvent(QShowEvent *event)
{
    TrWidget::showEvent(event);

    ui->notesEdit->clear();
    ui->notesEdit->setFocus();
}

void FeedingPage::retranslateUi()
{
    ui->retranslateUi(this);
    rebuild();
}

void FeedingPage::onFeedClicked()
{
    const QString notes = ui->notesEdit->toPlainText();
    ui->notesEdit->clear();
    emit feedingRequested(m_animal.base.id, notes);
}

void FeedingPage::rebuild()
{
    ui->feedButton->setEnabled(true);
    clearRationRows();

    ui->subtitleLabel->setText(
        tr("%1 — feeding registration").arg(m_animal.base.nickname));
    ui->statusValue->setText(tr("%1 h • Schedule: %2")
        .arg(m_animal.base.hoursSinceFed).arg(m_animal.feedingFrequency));
    ui->speciesValue->setText(m_animal.base.species);
    ui->genderValue->setText(m_animal.base.gender);
    ui->ageValue->setText(tr("%1 years").arg(m_animal.base.age));
    ui->rationTitle->setText(tr("Ration: %1").arg(m_animal.rationName));

    for (const KeeperData::RationIngredient &ingredient : m_ration) {
        ui->rationLayout->addWidget(new RationRow(ingredient, ui->rationContainer));
    }
}

void FeedingPage::clearRationRows()
{
    while (QLayoutItem *item = ui->rationLayout->takeAt(0)) {
        if (QWidget *widget = item->widget()) {
            delete widget;
        }
        delete item;
    }
}
