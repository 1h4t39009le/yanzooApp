#include "AnimalsPage.hpp"
#include "ui_AnimalsPage.h"

#include "Widgets/ListCardDelegate.hpp"
#include "Common/WidgetUpdateGuard.hpp"

#include <QListWidgetItem>

AnimalsPage::AnimalsPage(QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::AnimalsPage>())
{
    ui->setupUi(this);

    ui->animalList->setItemDelegate(new ListCardDelegate(ui->animalList));

    connect(ui->animalList, &QListWidget::itemClicked,
            this, [this](QListWidgetItem *item) {
        if (item) {
            emit animalSelected(item->data(Qt::UserRole).toInt());
        }
    });

    setUnavailable();
}

AnimalsPage::~AnimalsPage() = default;

void AnimalsPage::setAnimals(const QList<KeeperData::AnimalInfo> &animals)
{
    m_animals = animals;
    rebuild();
}

void AnimalsPage::setUnavailable()
{
    m_animals.clear();
    ui->animalList->clear();
    ui->animalList->clearSelection();
    ui->animalList->setCurrentRow(-1);
    ui->emptyLabel->setVisible(true);
    ui->animalList->setVisible(false);
}

void AnimalsPage::showEvent(QShowEvent *event)
{
    TrWidget::showEvent(event);
    ui->animalList->clearSelection();
    ui->animalList->setCurrentRow(-1);
}

void AnimalsPage::retranslateUi()
{
    ui->retranslateUi(this);
    rebuild();
}

void AnimalsPage::rebuild()
{
    WidgetUpdateGuard guard(ui->animalList);
    ui->animalList->clear();
    for (const KeeperData::AnimalInfo &animal : m_animals) {
        const QString subtitle = tr("%1, age %2, fed %3 h ago")
                                     .arg(animal.species)
                                     .arg(animal.age)
                                     .arg(animal.hoursSinceFed);

        const QString title = animal.nickname.isEmpty() ? animal.species : animal.nickname;

        auto *item = new QListWidgetItem();
        item->setData(Qt::UserRole, animal.id);
        item->setData(Qt::DisplayRole, title);
        item->setData(ListCardDelegate::SubtitleRole, subtitle);
        ui->animalList->addItem(item);
    }

    ui->emptyLabel->setVisible(false);
    ui->animalList->setVisible(true);
}
