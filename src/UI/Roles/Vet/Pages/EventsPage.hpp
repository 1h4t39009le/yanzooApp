#ifndef EVENTSPAGE_HPP
#define EVENTSPAGE_HPP

#include <QList>
#include <memory>

#include "VetData.hpp"
#include "Widgets/TrWidget.hpp"

namespace Ui {
class EventsPage;
}

// Список медицинских мероприятий, назначенных текущему ветеринарному врачу.
class EventsPage : public TrWidget
{
    Q_OBJECT

public:
    explicit EventsPage(QWidget *parent = nullptr);
    ~EventsPage() override;

    void setEvents(const QList<VetData::MedicalEventInfo> &events);

signals:
    void eventSelected(int eventId);

protected:
    void showEvent(QShowEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;
    void retranslateUi() override;

private:
    void rebuild();
    void openCurrentItem();

    std::unique_ptr<Ui::EventsPage> ui;
    QList<VetData::MedicalEventInfo> m_events;
};

#endif // EVENTSPAGE_HPP
