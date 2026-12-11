#pragma once

#include <QWidget>
#include <memory>

#include "Core/Entities/Employee.hpp"
#include "Core/Session/ZootechSession.hpp"
#include "Widgets/TrWidget.hpp"
#include "ZootechData.hpp"

class ActionDialog;
class NavigationWidget;
class ZootechNavigableWidget;
class ZootechEnclosurePage;
class ZootechAnimalsPage;
class ZootechAnimalPage;

namespace Ui {
class ZootechMainWidget;
}

class ZootechMainWidget : public TrWidget
{
    Q_OBJECT

public:
    explicit ZootechMainWidget(ZootechSession* session, QWidget* parent = nullptr);
    ~ZootechMainWidget() override;

private slots:
    // Session: layers
    void onGlobalLayer(const ZootechSession::GlobalLoader::State& state);
    void onEnclosureLayer(const ZootechSession::EnclosureLoader::State& state);
    void onAnimalLayer(const ZootechSession::AnimalLoader::State& state);
    void onRationAssignmentLayer(const ZootechSession::RationAssignmentLoader::State& state);
    void onMovementLayer(const ZootechSession::AnimalMovementLoader::State& state);
    void onMedEventAssignmentLayer(const ZootechSession::MedEventAssignmentLoader::State& state);
    void onRegAdmissionLayer(const ZootechSession::RegAdmissionLoader::State& state);
    // Page children
    void onEnclosureSelected(int enclosureId);
    void onAnimalSelected(int animalId);
    void onRationChangeRequested();
    void onMovementRequested();
    void onExitRequested();
    void onAdmissionRegistrationRequested();
    void onEnclosureRegistrationRequested();
    void onRationRegistrationRequested();
    void onMedEventAssignmentRequested();
    // Dialog
    void onDialogAccepted();
    // Navigation
    void onPageLoaded(int index);

protected:
    void retranslateUi() override;

private:
    enum class ActiveForm { None, Ration, Move, Exit, Admission, EnclosureReg, RationReg, MedEvent };

    void showEnclosureDialog();
    void showRationRegistrationDialog();
    void showExitDialog();

    std::unique_ptr<Ui::ZootechMainWidget> ui;
    ZootechSession* m_session{nullptr};
    ActionDialog* m_actionDialog{nullptr};
    NavigationWidget* m_navigation{nullptr};
    ZootechNavigableWidget* m_navigable{nullptr};
    ActiveForm m_activeForm{ActiveForm::None};
    QList<ZootechData::RationInfo> m_availableRations;
    QList<ZootechData::EnclosureInfo> m_availableEnclosures;
    QList<Employee> m_availableVets;
    int m_selectedAnimalId{0};
    int m_selectedEnclosureId{0};

    ZootechEnclosurePage* m_enclosurePage{nullptr};
    ZootechAnimalsPage* m_animalsPage{nullptr};
    ZootechAnimalPage* m_animalPage{nullptr};
};
