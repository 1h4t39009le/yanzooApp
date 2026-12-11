#include "ActionDialog.hpp"
#include "ui_ActionDialog.h"

#include <QPushButton>

ActionDialog::ActionDialog(QWidget* parent)
    : TrDialog(parent)
    , ui(std::make_unique<Ui::ActionDialog>())
{
    ui->setupUi(this);

    connect(ui->okButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

ActionDialog::~ActionDialog() = default;

void ActionDialog::setActionForm(ActionForm* form)
{
    if (m_form) {
        ui->contentLayout->removeWidget(m_form);
        delete m_form;
    }

    m_form = form;
    if (m_form) {
        m_form->setParent(ui->contentHost);
        ui->contentLayout->addWidget(m_form);
    }

    retranslateUi();
}

void ActionDialog::retranslateUi()
{
    ui->retranslateUi(this);

    if (m_form) {
        const QString title = m_form->actionDetailed();
        setWindowTitle(title);
        ui->titleLabel->setText(title);
        ui->okButton->setText(m_form->actionShort());
    }
}
