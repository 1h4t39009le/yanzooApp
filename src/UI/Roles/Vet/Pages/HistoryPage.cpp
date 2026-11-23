#include "HistoryPage.hpp"
#include "ui_HistoryPage.h"

#include "Common/WidgetUpdateGuard.hpp"
#include "Widgets/ListCardDelegate.hpp"

#include <QListWidgetItem>

HistoryPage::HistoryPage(QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::HistoryPage>())
{
    ui->setupUi(this);

    ui->historyList->setMouseTracking(true);
    ui->historyList->viewport()->setMouseTracking(true);
    ui->historyList->setSelectionMode(QAbstractItemView::NoSelection);
    ui->historyList->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->historyList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->historyList->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    ui->historyList->setItemDelegate(new ListCardDelegate(ui->historyList));
    ui->historyList->setUniformItemSizes(true);

    rebuild();
}

HistoryPage::~HistoryPage() = default;

void HistoryPage::setAnimalName(const QString &nickname)
{
    m_animalName = nickname;
    rebuild();
}

void HistoryPage::setHistory(const QList<VetData::MedicalHistoryEntry> &history)
{
    m_history = history;
    rebuild();
}

void HistoryPage::retranslateUi()
{
    ui->retranslateUi(this);
    rebuild();
}

void HistoryPage::rebuild()
{
    WidgetUpdateGuard guard(ui->historyList);
    ui->historyList->clear();

    ui->subtitleLabel->setText(
        m_animalName.isEmpty()
            ? tr("Animal — medical history")
            : tr("Animal: %1").arg(m_animalName));

    for (const VetData::MedicalHistoryEntry &entry : m_history) {
        const QString title = entry.type.isEmpty()
            ? tr("Medical event")
            : entry.type;
        const QString result = entry.result.isEmpty()
            ? tr("No result")
            : entry.result;
        const QString subtitle = tr("%1 — %2")
                                     .arg(entry.date.isValid()
                                              ? entry.date.toString(QStringLiteral("dd.MM.yyyy HH:mm"))
                                              : QStringLiteral("—"))
                                     .arg(result);

        auto *item = new QListWidgetItem();
        item->setData(Qt::DisplayRole, title);
        item->setData(ListCardDelegate::SubtitleRole, subtitle);
        item->setData(ListCardDelegate::BadgeRole,
                      entry.date.isValid()
                          ? entry.date.toString(QStringLiteral("HH:mm"))
                          : QString());
        ui->historyList->addItem(item);
    }

    const bool empty = m_history.isEmpty();
    ui->emptyLabel->setVisible(empty);
    ui->historyList->setVisible(!empty);
}
