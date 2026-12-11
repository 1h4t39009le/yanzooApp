#include "ZootechActionForms.hpp"

#include <QPushButton>
#include <cstdint>

#include "Common/UIHelpers.hpp"

#include "ui_ZootechAdmissionForm.h"
#include "ui_ZootechEnclosureForm.h"
#include "ui_ZootechExitForm.h"
#include "ui_ZootechMedEventForm.h"
#include "ui_ZootechMoveForm.h"
#include "ui_ZootechRationForm.h"
#include "ui_ZootechRationRegistrationForm.h"

#include "ZootechIngredientRow.hpp"

// ZootechRationForm

ZootechRationForm::ZootechRationForm(QWidget* parent)
    : ActionForm(parent)
    , ui(std::make_unique<Ui::ZootechRationForm>())
{
    ui->setupUi(this);
}

ZootechRationForm::~ZootechRationForm() = default;

QString ZootechRationForm::actionDetailed() const { return tr("Change ration"); }
QString ZootechRationForm::actionShort() const { return tr("Assign"); }

void ZootechRationForm::retranslateUi() { ui->retranslateUi(this); }

void ZootechRationForm::setRations(const QList<ZootechData::RationInfo>& rations)
{
    ui->rationCombo->clear();
    for (const ZootechData::RationInfo& ration : rations) {
        ui->rationCombo->addItem(ration.name, ration.id);
    }
}

int ZootechRationForm::selectedRationId() const
{
    return ui->rationCombo->currentData().toInt();
}

// ZootechMoveForm

ZootechMoveForm::ZootechMoveForm(QWidget* parent)
    : ActionForm(parent)
    , ui(std::make_unique<Ui::ZootechMoveForm>())
{
    ui->setupUi(this);
}

ZootechMoveForm::~ZootechMoveForm() = default;

QString ZootechMoveForm::actionDetailed() const { return tr("Move animal"); }
QString ZootechMoveForm::actionShort() const { return tr("Move"); }

void ZootechMoveForm::retranslateUi() { ui->retranslateUi(this); }

void ZootechMoveForm::setEnclosures(const QList<ZootechData::EnclosureInfo>& enclosures)
{
    ui->enclosureCombo->clear();
    for (const ZootechData::EnclosureInfo& enclosure : enclosures) {
        ui->enclosureCombo->addItem(enclosure.name, enclosure.id);
    }
}

int ZootechMoveForm::selectedEnclosureId() const
{
    return ui->enclosureCombo->currentData().toInt();
}

// ZootechExitForm

ZootechExitForm::ZootechExitForm(QWidget* parent)
    : ActionForm(parent)
    , ui(std::make_unique<Ui::ZootechExitForm>())
{
    ui->setupUi(this);
}

ZootechExitForm::~ZootechExitForm() = default;

QString ZootechExitForm::actionDetailed() const { return tr("Send to rest"); }
QString ZootechExitForm::actionShort() const { return tr("Send"); }

void ZootechExitForm::retranslateUi() { ui->retranslateUi(this); }

// ZootechMedEventForm

ZootechMedEventForm::ZootechMedEventForm(QWidget* parent)
    : ActionForm(parent)
    , ui(std::make_unique<Ui::ZootechMedEventForm>())
{
    ui->setupUi(this);
    // Данные комбо привязаны к enum, а не к тексту из .ui.
    ui->typeCombo->setItemData(0, static_cast<int>(MedEventType::CheckUp));
    ui->typeCombo->setItemData(1, static_cast<int>(MedEventType::Vaccination));
    ui->typeCombo->setItemData(2, static_cast<int>(MedEventType::Treatment));
}

ZootechMedEventForm::~ZootechMedEventForm() = default;

QString ZootechMedEventForm::actionDetailed() const { return tr("Assign med event"); }
QString ZootechMedEventForm::actionShort() const { return tr("Assign"); }

void ZootechMedEventForm::retranslateUi() { ui->retranslateUi(this); }

void ZootechMedEventForm::setVets(const QList<Employee>& vets)
{
    ui->vetCombo->clear();
    for (const Employee& vet : vets) {
        ui->vetCombo->addItem(vet.fullName, vet.id.value);
    }
}

EmployeeId ZootechMedEventForm::vetId() const
{
    return EmployeeId{static_cast<std::uint64_t>(ui->vetCombo->currentData().toULongLong())};
}

MedEventType ZootechMedEventForm::type() const
{
    return static_cast<MedEventType>(ui->typeCombo->currentData().toInt());
}

// ZootechAdmissionForm

ZootechAdmissionForm::ZootechAdmissionForm(QWidget* parent)
    : ActionForm(parent)
    , ui(std::make_unique<Ui::ZootechAdmissionForm>())
{
    ui->setupUi(this);
    ui->birthDateEdit->setDate(QDate::currentDate());
}

ZootechAdmissionForm::~ZootechAdmissionForm() = default;

QString ZootechAdmissionForm::actionDetailed() const { return tr("Register admission"); }
QString ZootechAdmissionForm::actionShort() const { return tr("Register"); }

void ZootechAdmissionForm::retranslateUi() { ui->retranslateUi(this); }

void ZootechAdmissionForm::setEnclosures(const QList<ZootechData::EnclosureInfo>& enclosures)
{
    ui->enclosureCombo->clear();
    for (const ZootechData::EnclosureInfo& enclosure : enclosures) {
        ui->enclosureCombo->addItem(enclosure.name, enclosure.id);
    }
}

void ZootechAdmissionForm::setRations(const QList<ZootechData::RationInfo>& rations)
{
    ui->rationCombo->clear();
    for (const ZootechData::RationInfo& ration : rations) {
        ui->rationCombo->addItem(ration.name, ration.id);
    }
}

QString ZootechAdmissionForm::nickname() const { return ui->nicknameEdit->text(); }
QString ZootechAdmissionForm::species() const { return ui->speciesEdit->text(); }
QString ZootechAdmissionForm::gender() const { return ui->genderCombo->currentText(); }
QDate ZootechAdmissionForm::birthDate() const { return ui->birthDateEdit->date(); }
int ZootechAdmissionForm::enclosureId() const { return ui->enclosureCombo->currentData().toInt(); }
int ZootechAdmissionForm::rationId() const { return ui->rationCombo->currentData().toInt(); }

// ZootechEnclosureForm

ZootechEnclosureForm::ZootechEnclosureForm(QWidget* parent)
    : ActionForm(parent)
    , ui(std::make_unique<Ui::ZootechEnclosureForm>())
{
    ui->setupUi(this);
}

ZootechEnclosureForm::~ZootechEnclosureForm() = default;

QString ZootechEnclosureForm::actionDetailed() const { return tr("Register enclosure"); }
QString ZootechEnclosureForm::actionShort() const { return tr("Register"); }

void ZootechEnclosureForm::retranslateUi() { ui->retranslateUi(this); }

QString ZootechEnclosureForm::name() const { return ui->nameEdit->text(); }
QString ZootechEnclosureForm::type() const { return ui->typeCombo->currentText(); }
int ZootechEnclosureForm::capacity() const { return ui->capacitySpin->value(); }

// ZootechRationRegistrationForm

ZootechRationRegistrationForm::ZootechRationRegistrationForm(QWidget* parent)
    : ActionForm(parent)
    , ui(std::make_unique<Ui::ZootechRationRegistrationForm>())
{
    ui->setupUi(this);
    connect(ui->addButton, &QPushButton::clicked,
            this, &ZootechRationRegistrationForm::addIngredient);
    addIngredient();
}

ZootechRationRegistrationForm::~ZootechRationRegistrationForm() = default;

QString ZootechRationRegistrationForm::actionDetailed() const { return tr("Register ration"); }
QString ZootechRationRegistrationForm::actionShort() const { return tr("Register"); }

void ZootechRationRegistrationForm::retranslateUi() { ui->retranslateUi(this); }

void ZootechRationRegistrationForm::addIngredient()
{
    auto* row = new ZootechIngredientRow(this);
    connect(row, &ZootechIngredientRow::removeRequested,
            this, [this, row] { removeIngredient(row); });

    ui->ingredientLayout->addWidget(row);
    m_ingredientRows.append(row);
}

void ZootechRationRegistrationForm::removeIngredient(ZootechIngredientRow* row)
{
    m_ingredientRows.removeAll(row);
    ui->ingredientLayout->removeWidget(row);
    delete row;
}

QString ZootechRationRegistrationForm::name() const { return ui->nameEdit->text(); }
QString ZootechRationRegistrationForm::frequency() const { return ui->frequencyEdit->text(); }

QList<ZootechData::RationIngredient> ZootechRationRegistrationForm::ingredients() const
{
    QList<ZootechData::RationIngredient> result;
    UiHelpers::fillParsed(result, m_ingredientRows,
                          [](const ZootechIngredientRow* row) {
                              return ZootechData::RationIngredient{
                                  row->name(), row->amount(), row->unit()};
                          });
    return result;
}
