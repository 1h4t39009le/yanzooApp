#pragma once

#include <QList>
#include <QString>
#include <QWidget>

#include "Widgets/TrWidget.hpp"

class QAction;

// Контракт владельца страниц: по индексу загружает страницу и сообщает
// навигации её заголовок и доступные действия.
class NavigableWidget : public TrWidget
{
    Q_OBJECT

public:
    explicit NavigableWidget(QWidget* parent = nullptr);
    ~NavigableWidget() override = default;

    void requestPage(int index);

public slots:
    virtual void loadPage(int index) = 0;

signals:
    void pageRequested(int index);
    void pageLoaded(int index,
                    const QString& title,
                    const QList<QAction*>& actions);

protected:
    void emitPageLoaded(int index,
                        const QString& title,
                        const QList<QAction*>& actions);
};
