#include "RegistrationPage.hpp"
#include "ui_RegistrationPage.h"

RegistrationPage::RegistrationPage(QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::RegistrationPage>())
{
    ui->setupUi(this);

    connect(ui->saveButton, &QPushButton::clicked,
            this, &RegistrationPage::onSaveClicked);
    connect(ui->historyButton, &QPushButton::clicked,
            this, &RegistrationPage::onHistoryClicked);

    setUnavailable();
}

RegistrationPage::~RegistrationPage() = default;

void RegistrationPage::setEvent(const VetData::MedicalEventInfo &event)
{
    m_event = event;
    ui->resultEdit->clear();
    rebuild();
}

void RegistrationPage::setAnimal(const VetData::AnimalInfo &animal)
{
    m_animal = animal;
    rebuild();
}

void RegistrationPage::setUnavailable()
{
    m_event = {};
    m_animal = {};
    ui->resultEdit->clear();
    ui->saveButton->setEnabled(false);
    ui->historyButton->setEnabled(false);
    ui->eventTypeValue->clear();
    ui->assignedValue->clear();
    ui->speciesValue->clear();
    ui->nicknameValue->clear();
    ui->genderValue->clear();
    ui->ageValue->clear();
}

void RegistrationPage::showEvent(QShowEvent *event)
{
    TrWidget::showEvent(event);
    ui->resultEdit->setFocus();
}

void RegistrationPage::retranslateUi()
{
    ui->retranslateUi(this);
    rebuild();
}

void RegistrationPage::onSaveClicked()
{
    emit resultSubmitted(m_event.id, ui->resultEdit->toPlainText());
}

void RegistrationPage::onHistoryClicked()
{
    emit historyRequested(m_event.animalId);
}

void RegistrationPage::rebuild()
{
    ui->saveButton->setEnabled(true);
    ui->historyButton->setEnabled(true);

    ui->eventTypeValue->setText(m_event.type);
    ui->assignedValue->setText(
        tr("Assigned to: %1").arg(m_event.date.toString(QStringLiteral("dd.MM.yyyy HH:mm"))));
    ui->speciesValue->setText(m_animal.species);
    ui->nicknameValue->setText(m_animal.nickname);
    ui->genderValue->setText(m_animal.gender);
    ui->ageValue->setText(tr("%1 years").arg(m_animal.age));
}
