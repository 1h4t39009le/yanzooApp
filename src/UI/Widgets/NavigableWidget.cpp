#include "NavigableWidget.hpp"

NavigableWidget::NavigableWidget(QWidget* parent)
    : TrWidget(parent)
{}

void NavigableWidget::requestPage(int index)
{
    emit pageRequested(index);
}

void NavigableWidget::emitPageLoaded(int index,
                                     const QString& title,
                                     const QList<QAction*>& actions)
{
    emit pageLoaded(index, title, actions);
}
