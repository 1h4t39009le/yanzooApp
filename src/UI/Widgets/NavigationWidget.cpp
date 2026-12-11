#include "NavigationWidget.hpp"
#include "ui_NavigationWidget.h"

#include <QAction>
#include <QMenu>
#include <QPushButton>

NavigationWidget::NavigationWidget(QWidget* parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::NavigationWidget>())
{
    ui->setupUi(this);

    connect(ui->backButton, &QPushButton::clicked,
            this, &NavigationWidget::goBack);
}

NavigationWidget::~NavigationWidget() = default;

void NavigationWidget::addPage(QWidget* page)
{
    if (page && ui->pageStack->indexOf(page) < 0) {
        ui->pageStack->addWidget(page);
    }
}

void NavigationWidget::goPage(QWidget* page)
{
    if (!page) {
        return;
    }

    ui->pageStack->setCurrentWidget(page);
    updateChrome();
    emit pageChanged(page);
}

void NavigationWidget::goBack()
{
    const int index = ui->pageStack->currentIndex();
    if (index > 0) {
        goPage(ui->pageStack->widget(index - 1));
    }
}

QWidget* NavigationWidget::currentPage() const
{
    return ui->pageStack->currentWidget();
}

int NavigationWidget::currentIndex() const
{
    return ui->pageStack->currentIndex();
}

int NavigationWidget::count() const
{
    return ui->pageStack->count();
}

QWidget* NavigationWidget::page(int index) const
{
    return ui->pageStack->widget(index);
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
    updateChrome();
}

void NavigationWidget::updateChrome()
{
    const bool canGoBack = ui->pageStack->currentIndex() > 0;

    ui->backButton->setVisible(canGoBack);
    ui->actionsButton->setVisible(m_hasActions);
    ui->topBar->setVisible(canGoBack || m_hasActions);
}

void NavigationWidget::retranslateUi()
{
    ui->retranslateUi(this);
}
