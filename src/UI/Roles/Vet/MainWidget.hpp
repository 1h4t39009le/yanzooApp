#ifndef VETMAINWIDGET_HPP
#define VETMAINWIDGET_HPP

#include <QWidget>
#include <memory>

#include "Core/Session/VetSession.hpp"
#include "Widgets/TrWidget.hpp"

class EventsPage;
class RegistrationPage;
class HistoryPage;
class NavigationWidget;
class VetNavigableWidget;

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
//Session
    void onGlobalLayer(const VetSession::GlobalLoader::State &state);
    void onMedEventLayer(const VetSession::MedEventLoader::State &state);
//Page children
	void onEventSelected(int eventId);
    void onResultSubmitted(int eventId, const QString &result);
    void onHistoryRequested(int animalId);
//Navigation
    void onPageLoaded(int index);

protected:
    void retranslateUi() override;

private:
    std::unique_ptr<Ui::VetMainWidget> ui;
    VetSession *m_session{nullptr};
    NavigationWidget *m_navigation{nullptr};
    VetNavigableWidget *m_navigable{nullptr};

    EventsPage *m_eventsPage{nullptr};
    RegistrationPage *m_registrationPage{nullptr};
    HistoryPage *m_historyPage{nullptr};
};

#endif // VETMAINWIDGET_HPP
