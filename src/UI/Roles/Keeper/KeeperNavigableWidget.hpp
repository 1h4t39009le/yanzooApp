#pragma once

#include <QWidget>
#include <memory>

#include "Widgets/NavigableWidget.hpp"

class EnclosurePage;
class AnimalsPage;
class FeedingPage;

namespace Ui {
class KeeperNavigableWidget;
}

class KeeperNavigableWidget : public NavigableWidget
{
    Q_OBJECT

public:
    explicit KeeperNavigableWidget(QWidget* parent = nullptr);
    ~KeeperNavigableWidget() override;

    EnclosurePage* enclosurePage() const;
    AnimalsPage* animalsPage() const;
    FeedingPage* feedingPage() const;

public slots:
    void loadPage(int index) override;

protected:
    void retranslateUi() override;

private:
    QString titleFor(int index) const;

    std::unique_ptr<Ui::KeeperNavigableWidget> ui;
    int m_currentIndex{0};
};
