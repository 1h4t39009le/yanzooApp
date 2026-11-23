#include "RegistrationPage.hpp"
#include "ui_RegistrationPage.h"

RegistrationPage::RegistrationPage(QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::RegistrationPage>())
{
    ui->setupUi(this);

    ui->saveButton->setEnabled(false);
    ui->historyButton->setEnabled(false);

    connect(ui->saveButton, &QPushButton::clicked,
            this, &RegistrationPage::onSaveClicked);
    connect(ui->historyButton, &QPushButton::clicked,
            this, &RegistrationPage::onHistoryClicked);

    rebuild();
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
    if (m_event.id <= 0) {
        return;
    }

    emit resultSubmitted(m_event.id, ui->resultEdit->toPlainText());
}

void RegistrationPage::onHistoryClicked()
{
    if (m_event.animalId <= 0) {
        return;
    }

    emit historyRequested(m_event.animalId);
}

void RegistrationPage::rebuild()
{
    const bool hasEvent = m_event.id > 0;
    const bool hasAnimal = m_animal.id > 0;

    ui->saveButton->setEnabled(hasEvent);
    ui->historyButton->setEnabled(hasEvent && m_event.animalId > 0);

    ui->eventTypeValue->setText(m_event.type.isEmpty()
                                    ? tr("Medical event")
                                    : m_event.type);
    ui->assignedValue->setText(
        tr("Assigned to: %1")
            .arg(m_event.date.isValid()
                     ? m_event.date.toString(QStringLiteral("dd.MM.yyyy HH:mm"))
                     : QStringLiteral("—")));

    ui->animalIdValue->setText(hasAnimal
                                   ? QString::number(m_animal.id)
                                   : QStringLiteral("—"));
    ui->enclosureValue->setText(hasAnimal
                                    ? QString::number(m_animal.enclosureId)
                                    : QStringLiteral("—"));
    ui->speciesValue->setText(m_animal.species.isEmpty()
                                  ? QStringLiteral("—")
                                  : m_animal.species);
    ui->nicknameValue->setText(m_animal.nickname.isEmpty()
                                   ? QStringLiteral("—")
                                   : m_animal.nickname);
    ui->genderValue->setText(m_animal.gender.isEmpty()
                                 ? QStringLiteral("—")
                                 : m_animal.gender);
    ui->ageValue->setText(hasAnimal
                              ? tr("%1 years").arg(m_animal.age)
                              : QStringLiteral("—"));
    ui->hoursSinceFedValue->setText(hasAnimal
                                        ? tr("%1 h").arg(m_animal.hoursSinceFed)
                                        : QStringLiteral("—"));
    ui->rationValue->setText(hasAnimal
                                 ? QString::number(m_animal.rationId)
                                 : QStringLiteral("—"));
}
