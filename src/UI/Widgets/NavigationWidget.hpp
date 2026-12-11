#pragma once

#include <QList>
#include <QWidget>
#include <memory>

#include "Widgets/TrWidget.hpp"

class QAction;
class QMenu;

namespace Ui {
class NavigationWidget;
}

// Общая навигация ролей: верхняя панель (назад + действия) и область страниц.
// Обработчик goBack/goPage целиком живёт здесь; роли только подключают
// signal pageChanged, чтобы обновить меню действий и состояние сессии.
class NavigationWidget : public TrWidget
{
    Q_OBJECT

public:
    explicit NavigationWidget(QWidget* parent = nullptr);
    ~NavigationWidget() override;

    void addPage(QWidget* page);
    void goPage(QWidget* page);
    void goBack();

    QWidget* currentPage() const;
    int currentIndex() const;
    int count() const;
    QWidget* page(int index) const;

    void setActions(const QList<QAction*>& actions);

signals:
    void pageChanged(QWidget* page);

protected:
    void retranslateUi() override;

private:
    void updateChrome();

    std::unique_ptr<Ui::NavigationWidget> ui;
    QMenu* m_actionsMenu{nullptr};
    bool m_hasActions{false};
};
