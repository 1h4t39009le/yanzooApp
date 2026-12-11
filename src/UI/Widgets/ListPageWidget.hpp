#pragma once

#include <QList>
#include <QString>
#include <QVariant>
#include <QWidget>
#include <memory>

#include "Widgets/TrWidget.hpp"

namespace Ui {
class ListPageWidget;
}

struct ListPageItem
{
    QVariant id;
    QString title;
    QString subtitle;
    QString badge;
};

// Общая списочная страница: QListWidget с карточками + подпись пустого состояния.
// Страницы роли только готовят ListPageItem и задают текст пустого состояния.
class ListPageWidget : public TrWidget
{
    Q_OBJECT

public:
    explicit ListPageWidget(QWidget* parent = nullptr);
    ~ListPageWidget() override;

    void setItems(const QList<ListPageItem>& items);
    void setEmptyText(const QString& text);
    void setContentMargins(int margin);
    void setUnavailable();
    void clearSelection();

signals:
    void itemClicked(int id);

protected:
    void retranslateUi() override;

private:
    std::unique_ptr<Ui::ListPageWidget> ui;
};
