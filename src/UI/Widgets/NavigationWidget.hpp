#pragma once

#include <QList>
#include <QWidget>
#include <memory>

#include "Widgets/TrWidget.hpp"

class QAction;
class QMenu;
class NavigableWidget;

namespace Ui {
class NavigationWidget;
}

// Верхняя панель ролей: назад / заголовок / действия.
// Под панелью лежит contentHost, куда вставляется NavigableWidget.
class NavigationWidget : public TrWidget
{
    Q_OBJECT

public:
    explicit NavigationWidget(QWidget* parent = nullptr);
    NavigationWidget(NavigableWidget* navigable, QWidget* parent = nullptr);
    ~NavigationWidget() override;

    void setNavigable(NavigableWidget* navigable);

public slots:
    void goPage(int index);
    void goBack();

protected:
    void retranslateUi() override;

private slots:
    void applyPageLoaded(int index,
                         const QString& title,
                         const QList<QAction*>& actions);

private:
    void setActions(const QList<QAction*>& actions);

    std::unique_ptr<Ui::NavigationWidget> ui;
    NavigableWidget* m_navigable{nullptr};
    QMetaObject::Connection m_requestConnection;
    QMetaObject::Connection m_loadedConnection;
    QMenu* m_actionsMenu{nullptr};
    int m_currentIndex{0};
    bool m_hasActions{false};
};
