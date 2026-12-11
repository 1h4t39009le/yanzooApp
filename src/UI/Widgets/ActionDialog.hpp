#pragma once

#include <memory>

#include "Widgets/ActionForm.hpp"
#include "Widgets/TrDialog.hpp"

namespace Ui {
class ActionDialog;
}

class ActionDialog : public TrDialog
{
    Q_OBJECT

public:
    explicit ActionDialog(QWidget* parent = nullptr);
    ~ActionDialog() override;

    void setActionForm(ActionForm* form);
    ActionForm* form() const { return m_form; }

protected:
    void retranslateUi() override;

private:
    std::unique_ptr<Ui::ActionDialog> ui;
    ActionForm* m_form{nullptr};
};
