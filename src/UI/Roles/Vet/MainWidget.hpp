#ifndef VETMAINWIDGET_HPP
#define VETMAINWIDGET_HPP

#include <QWidget>
#include <memory>

#include "Core/UserSession/VetAccessView.hpp"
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
    explicit VetMainWidget(QWidget *parent = nullptr);
    ~VetMainWidget() override;

    // Вьюха принадлежит Core (UserSession): виджет только читает её
    // и подписывается на сигналы, но не удаляет.
    void setAccess(VetAccessView *view);

private slots:
    void onAssignedMedicalEventsLoaded(const QList<VetAccessView::MedicalEventInfo> &events);
    void onEventSelected(int eventId);
    void onAnimalLoaded(const VetAccessView::AnimalInfo &animal);
    void onMedicalHistoryLoaded(int animalId,
                                const QList<VetAccessView::MedicalHistoryEntry> &history);
    void onResultSubmitted(int eventId, const QString &result);
    void onHistoryRequested(int animalId);

protected:
    void retranslateUi() override;

private:
    void setupPages();
    void goBack();
    void updateNavigation();

    std::unique_ptr<Ui::VetMainWidget> ui;
    EventsPage *m_eventsPage = nullptr;
    RegistrationPage *m_registrationPage = nullptr;
    HistoryPage *m_historyPage = nullptr;
    QList<VetAccessView::MedicalEventInfo> m_events;
    VetAccessView *m_access = nullptr;
};

#endif // VETMAINWIDGET_HPP
