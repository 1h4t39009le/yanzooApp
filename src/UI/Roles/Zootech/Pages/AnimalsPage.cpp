#include "AnimalsPage.hpp"
#include "ui_ZootechAnimalsPage.h"

#include <QListWidgetItem>

#include "Common/WidgetUpdateGuard.hpp"
#include "Widgets/ListCardDelegate.hpp"

ZootechAnimalsPage::ZootechAnimalsPage(QWidget* parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::ZootechAnimalsPage>())
{
    ui->setupUi(this);

    ui->animalList->setItemDelegate(new ListCardDelegate(ui->animalList));

    connect(ui->animalList, &QListWidget::itemClicked,
            this, [this](QListWidgetItem* item) {
        if (item) {
            emit animalSelected(item->data(Qt::UserRole).toInt());
        }
    });

    setUnavailable();
}

ZootechAnimalsPage::~ZootechAnimalsPage() = default;

void ZootechAnimalsPage::setAnimals(const QList<ZootechData::AnimalInfo>& animals)
{
    m_animals = animals;
    rebuild();
}

void ZootechAnimalsPage::setUnavailable()
{
    m_animals.clear();
    ui->animalList->clear();
    ui->animalList->clearSelection();
    ui->animalList->setCurrentRow(-1);
    ui->emptyLabel->setVisible(true);
    ui->animalList->setVisible(false);
}

void ZootechAnimalsPage::showEvent(QShowEvent* event)
{
    TrWidget::showEvent(event);
    ui->animalList->clearSelection();
    ui->animalList->setCurrentRow(-1);
}

void ZootechAnimalsPage::retranslateUi()
{
    ui->retranslateUi(this);
    rebuild();
}

void ZootechAnimalsPage::rebuild()
{
    WidgetUpdateGuard guard(ui->animalList);
    ui->animalList->clear();

    for (const ZootechData::AnimalInfo& animal : m_animals) {
        const QString subtitle = tr("%1, age %2")
                                     .arg(animal.species)
                                     .arg(animal.age);
        auto* item = new QListWidgetItem();
        item->setData(Qt::UserRole, animal.id);
        item->setData(Qt::DisplayRole,
                      animal.nickname.isEmpty() ? animal.species : animal.nickname);
        item->setData(ListCardDelegate::SubtitleRole, subtitle);
        ui->animalList->addItem(item);
    }

    ui->emptyLabel->setVisible(false);
    ui->animalList->setVisible(true);
}
