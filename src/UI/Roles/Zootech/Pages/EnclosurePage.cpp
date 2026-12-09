#include "EnclosurePage.hpp"
#include "ui_ZootechEnclosurePage.h"

#include "Widgets/ListCardDelegate.hpp"
#include "Common/WidgetUpdateGuard.hpp"

#include <QListWidgetItem>
#include <QMenu>

ZootechEnclosurePage::ZootechEnclosurePage(QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::ZootechEnclosurePage>())
{
    ui->setupUi(this);

    ui->enclosureList->setItemDelegate(new ListCardDelegate(ui->enclosureList));

    m_actionsMenu = new QMenu(this);
    m_actionsMenu->addAction(tr("Register admission"), this, [this] {
        emit admissionRegistrationRequested();
    });
    m_actionsMenu->addAction(tr("Register enclosure"), this, [this] {
        emit enclosureRegistrationRequested();
    });
    m_actionsMenu->addAction(tr("Register ration"), this, [this] {
        emit rationRegistrationRequested();
    });
    ui->actionsButton->setMenu(m_actionsMenu);

    connect(ui->enclosureList, &QListWidget::itemClicked,
            this, [this](QListWidgetItem *item) {
        if (item) {
            emit enclosureSelected(item->data(Qt::UserRole).toInt());
        }
    });

    setUnavailable();
}

ZootechEnclosurePage::~ZootechEnclosurePage() = default;

void ZootechEnclosurePage::setEnclosures(const QList<ZootechData::EnclosureInfo> &enclosures)
{
    m_enclosures = enclosures;
    rebuild();
}

void ZootechEnclosurePage::setUnavailable()
{
    m_enclosures.clear();
    ui->enclosureList->clear();
    ui->enclosureList->clearSelection();
    ui->enclosureList->setCurrentRow(-1);
    ui->emptyLabel->setVisible(true);
    ui->enclosureList->setVisible(false);
}

void ZootechEnclosurePage::showEvent(QShowEvent *event)
{
    TrWidget::showEvent(event);

    ui->enclosureList->clearSelection();
    ui->enclosureList->setCurrentRow(-1);
}

void ZootechEnclosurePage::retranslateUi()
{
    ui->retranslateUi(this);
    rebuild();
}

void ZootechEnclosurePage::rebuild()
{
    WidgetUpdateGuard guard(ui->enclosureList);
    ui->enclosureList->clear();

    for (const ZootechData::EnclosureInfo &enclosure : m_enclosures) {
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
