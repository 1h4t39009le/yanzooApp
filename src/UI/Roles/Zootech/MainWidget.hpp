#pragma once

#include <QWidget>
#include <memory>

#include "Core/Session/ZootechSession.hpp"
#include "Widgets/TrWidget.hpp"
#include "ZootechData.hpp"

class ZootechActionDialog;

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
    // Dialog
    void onDialogAccepted();
    // Ui elements
    void goBack();

protected:
    void retranslateUi() override;

private:
    enum class PendingAction { None, Ration, Move, Admission };
    enum class ActiveForm { None, Ration, Move, Exit, Admission, EnclosureReg, RationReg };

    void showRationDialog();
    void showMoveDialog();
    void showExitDialog();
    void showAdmissionDialog();
    void showEnclosureDialog();
    void showRationRegistrationDialog();
    void goPage(QWidget* page);

    std::unique_ptr<Ui::ZootechMainWidget> ui;
    ZootechSession* m_session{nullptr};
    ZootechActionDialog* m_actionDialog{nullptr};
    PendingAction m_pendingAction{PendingAction::None};
    ActiveForm m_activeForm{ActiveForm::None};
    QList<ZootechData::RationInfo> m_availableRations;
    QList<ZootechData::EnclosureInfo> m_availableEnclosures;
    int m_selectedAnimalId{0};
    int m_selectedEnclosureId{0};
};
