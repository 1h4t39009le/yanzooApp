#include "ListPageWidget.hpp"
#include "ui_ListPageWidget.h"

#include <QListWidgetItem>

#include "Common/WidgetUpdateGuard.hpp"
#include "Widgets/ListCardDelegate.hpp"

ListPageWidget::ListPageWidget(QWidget* parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::ListPageWidget>())
{
    ui->setupUi(this);
    ui->listWidget->setItemDelegate(new ListCardDelegate(ui->listWidget));

    connect(ui->listWidget, &QListWidget::itemClicked,
            this, [this](QListWidgetItem* item) {
        if (item) {
            emit itemClicked(item->data(Qt::UserRole).toInt());
        }
    });
}

ListPageWidget::~ListPageWidget() = default;

void ListPageWidget::setItems(const QList<ListPageItem>& items)
{
    WidgetUpdateGuard guard(ui->listWidget);
    ui->listWidget->clear();

    for (const ListPageItem& entry : items) {
        auto* item = new QListWidgetItem();
        item->setData(Qt::UserRole, entry.id);
        item->setData(Qt::DisplayRole, entry.title);
        item->setData(ListCardDelegate::SubtitleRole, entry.subtitle);
        item->setData(ListCardDelegate::BadgeRole, entry.badge);
        ui->listWidget->addItem(item);
    }

    ui->emptyLabel->setVisible(items.isEmpty());
    ui->listWidget->setVisible(!items.isEmpty());
}

void ListPageWidget::setEmptyText(const QString& text)
{
    ui->emptyLabel->setText(text);
}

void ListPageWidget::setContentMargins(int margin)
{
    ui->rootLayout->setContentsMargins(margin, margin, margin, margin);
}

void ListPageWidget::setUnavailable()
{
    ui->listWidget->clear();
    clearSelection();
    ui->emptyLabel->setVisible(true);
    ui->listWidget->setVisible(false);
}

void ListPageWidget::clearSelection()
{
    ui->listWidget->clearSelection();
    ui->listWidget->setCurrentRow(-1);
}

void ListPageWidget::retranslateUi()
{
    // Текст пустого состояния задаёт страница через setEmptyText().
}
