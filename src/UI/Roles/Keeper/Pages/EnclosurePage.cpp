#include "EnclosurePage.hpp"
#include "ui_EnclosurePage.h"

#include "Widgets/ListCardDelegate.hpp"
#include "Common/WidgetUpdateGuard.hpp"

#include <QListWidgetItem>

EnclosurePage::EnclosurePage(QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::EnclosurePage>())
{
    ui->setupUi(this);

    ui->enclosureList->setItemDelegate(new ListCardDelegate(ui->enclosureList));

    connect(ui->enclosureList, &QListWidget::itemClicked,
            this, [this](QListWidgetItem *item) {
        if (item) {
            emit enclosureSelected(item->data(Qt::UserRole).toInt());
        }
    });

    setUnavailable();
}

EnclosurePage::~EnclosurePage() = default;

void EnclosurePage::setEnclosures(const QList<KeeperData::EnclosureInfo> &enclosures)
{
    m_enclosures = enclosures;
    rebuild();
}

void EnclosurePage::setUnavailable()
{
    m_enclosures.clear();
    ui->enclosureList->clear();
    ui->enclosureList->clearSelection();
    ui->enclosureList->setCurrentRow(-1);
    ui->emptyLabel->setVisible(true);
    ui->enclosureList->setVisible(false);
}

void EnclosurePage::showEvent(QShowEvent *event)
{
    TrWidget::showEvent(event);

    ui->enclosureList->clearSelection();
    ui->enclosureList->setCurrentRow(-1);
}

void EnclosurePage::retranslateUi()
{
    ui->retranslateUi(this);
    rebuild();
}

void EnclosurePage::rebuild()
{
    WidgetUpdateGuard guard(ui->enclosureList);
    ui->enclosureList->clear();

    for (const KeeperData::EnclosureInfo &enclosure : m_enclosures) {
        auto *item = new QListWidgetItem();
        item->setData(Qt::UserRole, enclosure.id);
        item->setData(Qt::DisplayRole, enclosure.name);
        item->setData(ListCardDelegate::SubtitleRole,
                      tr("Animals: %1").arg(enclosure.animalCount));
        ui->enclosureList->addItem(item);
    }

    ui->emptyLabel->setVisible(false);
    ui->enclosureList->setVisible(true);
}
