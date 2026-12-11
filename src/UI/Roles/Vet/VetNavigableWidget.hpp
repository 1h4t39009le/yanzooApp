#pragma once

#include <QWidget>
#include <memory>

#include "Widgets/NavigableWidget.hpp"

class EventsPage;
class RegistrationPage;
class HistoryPage;

namespace Ui {
class VetNavigableWidget;
}

class VetNavigableWidget : public NavigableWidget
{
    Q_OBJECT

public:
    explicit VetNavigableWidget(QWidget* parent = nullptr);
    ~VetNavigableWidget() override;

    EventsPage* eventsPage() const;
    RegistrationPage* registrationPage() const;
    HistoryPage* historyPage() const;

public slots:
    void loadPage(int index) override;

protected:
    void retranslateUi() override;

private:
    QString titleFor(int index) const;

    std::unique_ptr<Ui::VetNavigableWidget> ui;
    int m_currentIndex{0};
};
