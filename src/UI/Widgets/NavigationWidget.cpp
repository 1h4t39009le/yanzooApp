#include "NavigationWidget.hpp"
#include "ui_NavigationWidget.h"

#include <QAction>
#include <QMenu>
#include <QPushButton>

#include "NavigableWidget.hpp"

NavigationWidget::NavigationWidget(QWidget* parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::NavigationWidget>())
{
    ui->setupUi(this);

    connect(ui->backButton, &QPushButton::clicked,
            this, &NavigationWidget::goBack);
}

NavigationWidget::NavigationWidget(NavigableWidget* navigable, QWidget* parent)
    : NavigationWidget(parent)
{
    setNavigable(navigable);
}

NavigationWidget::~NavigationWidget() = default;

void NavigationWidget::setNavigable(NavigableWidget* navigable)
{
    if (m_navigable == navigable) {
        return;
    }

    if (m_requestConnection) {
        disconnect(m_requestConnection);
        m_requestConnection = {};
    }
    if (m_loadedConnection) {
        disconnect(m_loadedConnection);
        m_loadedConnection = {};
    }

    if (m_navigable) {
        ui->contentLayout->removeWidget(m_navigable);
        delete m_navigable;
    }

    m_navigable = navigable;
    if (!m_navigable) {
        return;
    }

    m_navigable->setParent(ui->contentHost);
    ui->contentLayout->addWidget(m_navigable);

    m_requestConnection = connect(m_navigable, &NavigableWidget::pageRequested,
                                  this, &NavigationWidget::goPage);
    m_loadedConnection = connect(m_navigable, &NavigableWidget::pageLoaded,
                                 this, &NavigationWidget::applyPageLoaded);
}

void NavigationWidget::goPage(int index)
{
    if (m_navigable) {
        m_navigable->loadPage(index);
    }
}

void NavigationWidget::goBack()
{
    if (m_currentIndex > 0) {
        goPage(m_currentIndex - 1);
    }
}

void NavigationWidget::applyPageLoaded(int index,
                                       const QString& title,
                                       const QList<QAction*>& actions)
{
    m_currentIndex = index;
    ui->titleLabel->setText(title);
    setActions(actions);
}

void NavigationWidget::setActions(const QList<QAction*>& actions)
{
    if (!m_actionsMenu) {
        m_actionsMenu = new QMenu(this);
        ui->actionsButton->setMenu(m_actionsMenu);
    } else {
        m_actionsMenu->clear();
    }

    for (QAction* action : actions) {
        if (action) {
            m_actionsMenu->addAction(action);
        }
    }

    m_hasActions = !m_actionsMenu->actions().isEmpty();
    ui->actionsButton->setVisible(m_hasActions);
    ui->backButton->setVisible(m_currentIndex > 0);
}

void NavigationWidget::retranslateUi()
{
    const QString currentTitle = ui->titleLabel->text();
    ui->retranslateUi(this);
    ui->titleLabel->setText(currentTitle);
}
