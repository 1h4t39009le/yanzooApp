#ifndef VETMAINWIDGET_HPP
#define VETMAINWIDGET_HPP

#include <QWidget>
#include <memory>

#include "Core/Session/VetSession.hpp"
#include "Widgets/TrWidget.hpp"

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
//Ui elements
	void goBack();
protected:
    void retranslateUi() override;
private:
    void goPage(QWidget *page);

    std::unique_ptr<Ui::VetMainWidget> ui;
    VetSession *m_session = nullptr;
};

#endif // VETMAINWIDGET_HPP
