#ifndef EVENTSPAGE_HPP
#define EVENTSPAGE_HPP

#include <QList>

#include "VetData.hpp"
#include "Widgets/TrWidget.hpp"

class ListPageWidget;

class EventsPage : public TrWidget
{
    Q_OBJECT

public:
    explicit EventsPage(QWidget* parent = nullptr);
    ~EventsPage() override;

    void setEvents(const QList<VetData::MedicalEventInfo>& events);
    void setUnavailable();

signals:
    void eventSelected(int eventId);

protected:
    void showEvent(QShowEvent* event) override;
    void retranslateUi() override;

private:
    void rebuild();
    QString emptyText() const;

    ListPageWidget* m_list{nullptr};
    QList<VetData::MedicalEventInfo> m_events;
};

#endif // EVENTSPAGE_HPP
