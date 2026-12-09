#include "ZootechActionDialog.hpp"
#include "ui_ZootechActionDialog.h"

#include <QDialogButtonBox>
#include <QPushButton>
#include <QVBoxLayout>

ZootechActionDialog::ZootechActionDialog(QWidget* parent)
    : QDialog(parent)
    , ui(std::make_unique<Ui::ZootechActionDialog>())
{
    ui->setupUi(this);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                                         this);
    m_okButton = buttons->button(QDialogButtonBox::Ok);
    ui->rootLayout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

ZootechActionDialog::~ZootechActionDialog() = default;

void ZootechActionDialog::setTitle(const QString& title)
{
    ui->titleLabel->setText(title);
}

void ZootechActionDialog::setOkText(const QString& text)
{
    if (m_okButton) {
        m_okButton->setText(text);
    }
}

void ZootechActionDialog::setWidget(QWidget* widget)
{
    if (m_content) {
        ui->contentLayout->removeWidget(m_content);
        delete m_content;
    }

    m_content = widget;
    if (m_content) {
        m_content->setParent(ui->contentHost);
        ui->contentLayout->addWidget(m_content);
    }
}

void ZootechActionDialog::changeEvent(QEvent* event)
{
    QDialog::changeEvent(event);
    if (event->type() == QEvent::LanguageChange) {
        ui->retranslateUi(this);
    }
}
