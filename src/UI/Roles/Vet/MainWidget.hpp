#ifndef VETMAINWIDGET_HPP
#define VETMAINWIDGET_HPP

#include <QList>
#include <QWidget>
#include <memory>

#include "Core/Session/VetSession.hpp"
#include "VetData.hpp"
#include "Widgets/TrWidget.hpp"

class EventsPage;
class RegistrationPage;
class HistoryPage;

namespace Ui {
class VetMainWidget;
}

class VetMainWidget : public TrWidget
{
    Q_OBJECT

public:
    explicit VetMainWidget(VetSession *session, QWidget *parent = nullptr);
    ~VetMainWidget() override;

private slots:
    void onGlobalLayer(const VetSession::GlobalLayerState &state);
    void onMedEventLayer(const VetSession::MedEventLayerState &state);
    void onEventSelected(int eventId);
    void onResultSubmitted(int eventId, const QString &result);
    void onHistoryRequested(int animalId);

protected:
    void retranslateUi() override;

private:
    void connectPages();
    void goPage(QWidget *page);
    void goBack();

    std::unique_ptr<Ui::VetMainWidget> ui;
    EventsPage *m_eventsPage = nullptr;
    RegistrationPage *m_registrationPage = nullptr;
    HistoryPage *m_historyPage = nullptr;
    VetSession *m_session = nullptr;
    QList<VetData::MedicalEventInfo> m_events;
};

#endif // VETMAINWIDGET_HPP
