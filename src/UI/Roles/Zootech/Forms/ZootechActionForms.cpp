#include "ZootechActionForms.hpp"

#include <QComboBox>
#include <QDateEdit>
#include <cstdint>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

#include "ZootechIngredientRow.hpp"

ZootechRationForm::ZootechRationForm(QWidget* parent)
    : QWidget(parent)
    , m_combo(new QComboBox(this))
{
    auto* form = new QFormLayout(this);
    form->addRow(tr("Ration"), m_combo);
}

void ZootechRationForm::setRations(const QList<ZootechData::RationInfo>& rations)
{
    m_combo->clear();
    for (const ZootechData::RationInfo& ration : rations) {
        m_combo->addItem(ration.name, ration.id);
    }
}

int ZootechRationForm::selectedRationId() const
{
    return m_combo->currentData().toInt();
}

ZootechMoveForm::ZootechMoveForm(QWidget* parent)
    : QWidget(parent)
    , m_combo(new QComboBox(this))
{
    auto* form = new QFormLayout(this);
    form->addRow(tr("To enclosure"), m_combo);
}

void ZootechMoveForm::setEnclosures(const QList<ZootechData::EnclosureInfo>& enclosures)
{
    m_combo->clear();
    for (const ZootechData::EnclosureInfo& enclosure : enclosures) {
        m_combo->addItem(enclosure.name, enclosure.id);
    }
}

int ZootechMoveForm::selectedEnclosureId() const
{
    return m_combo->currentData().toInt();
}

ZootechExitForm::ZootechExitForm(QWidget* parent)
    : QWidget(parent)
{
    auto* form = new QFormLayout(this);
    form->addRow(new QLabel(tr("Animal will be sent to rest"), this));
}

ZootechMedEventForm::ZootechMedEventForm(QWidget* parent)
    : QWidget(parent)
    , m_vets(new QComboBox(this))
    , m_types(new QComboBox(this))
{
    m_types->addItem(QStringLiteral("Осмотр"), static_cast<int>(MedEventType::CheckUp));
    m_types->addItem(QStringLiteral("Вакцинация"), static_cast<int>(MedEventType::Vaccination));
    m_types->addItem(QStringLiteral("Лечение"), static_cast<int>(MedEventType::Treatment));

    auto* form = new QFormLayout(this);
    form->addRow(tr("Vet"), m_vets);
    form->addRow(tr("Event type"), m_types);
}

void ZootechMedEventForm::setVets(const QList<Employee>& vets)
{
    m_vets->clear();
    for (const Employee& vet : vets) {
        m_vets->addItem(vet.fullName(), vet.id.value);
    }
}

EmployeeId ZootechMedEventForm::vetId() const
{
    return EmployeeId{static_cast<std::uint64_t>(m_vets->currentData().toULongLong())};
}

MedEventType ZootechMedEventForm::type() const
{
    return static_cast<MedEventType>(m_types->currentData().toInt());
}

ZootechAdmissionForm::ZootechAdmissionForm(QWidget* parent)
    : QWidget(parent)
    , m_nickname(new QLineEdit(this))
    , m_species(new QLineEdit(this))
    , m_gender(new QComboBox(this))
    , m_birthDate(new QDateEdit(QDate::currentDate(), this))
    , m_enclosure(new QComboBox(this))
    , m_ration(new QComboBox(this))
{
    m_gender->addItems({QStringLiteral("Самец"), QStringLiteral("Самка")});
    m_birthDate->setDisplayFormat(QStringLiteral("dd.MM.yyyy"));

    auto* form = new QFormLayout(this);
    form->addRow(tr("Nickname"), m_nickname);
    form->addRow(tr("Species"), m_species);
    form->addRow(tr("Gender"), m_gender);
    form->addRow(tr("Birth date"), m_birthDate);
    form->addRow(tr("Enclosure"), m_enclosure);
    form->addRow(tr("Ration"), m_ration);
}

void ZootechAdmissionForm::setEnclosures(const QList<ZootechData::EnclosureInfo>& enclosures)
{
    m_enclosure->clear();
    for (const ZootechData::EnclosureInfo& enclosure : enclosures) {
        m_enclosure->addItem(enclosure.name, enclosure.id);
    }
}

void ZootechAdmissionForm::setRations(const QList<ZootechData::RationInfo>& rations)
{
    m_ration->clear();
    for (const ZootechData::RationInfo& ration : rations) {
        m_ration->addItem(ration.name, ration.id);
    }
}

QString ZootechAdmissionForm::nickname() const { return m_nickname->text(); }
QString ZootechAdmissionForm::species() const { return m_species->text(); }
QString ZootechAdmissionForm::gender() const { return m_gender->currentText(); }
QDate ZootechAdmissionForm::birthDate() const { return m_birthDate->date(); }
int ZootechAdmissionForm::enclosureId() const { return m_enclosure->currentData().toInt(); }
int ZootechAdmissionForm::rationId() const { return m_ration->currentData().toInt(); }

ZootechEnclosureForm::ZootechEnclosureForm(QWidget* parent)
    : QWidget(parent)
    , m_name(new QLineEdit(this))
    , m_type(new QComboBox(this))
    , m_capacity(new QSpinBox(this))
{
    m_type->addItems({QStringLiteral("Вольер"), QStringLiteral("Аквариум")});
    m_capacity->setRange(1, 100000);

    auto* form = new QFormLayout(this);
    form->addRow(tr("Name"), m_name);
    form->addRow(tr("Type"), m_type);
    form->addRow(tr("Capacity"), m_capacity);
}

QString ZootechEnclosureForm::name() const { return m_name->text(); }
QString ZootechEnclosureForm::type() const { return m_type->currentText(); }
int ZootechEnclosureForm::capacity() const { return m_capacity->value(); }

ZootechRationRegistrationForm::ZootechRationRegistrationForm(QWidget* parent)
    : QWidget(parent)
    , m_name(new QLineEdit(this))
    , m_frequency(new QLineEdit(this))
{
    auto* root = new QVBoxLayout(this);
    auto* form = new QFormLayout();
    form->addRow(tr("Name"), m_name);
    form->addRow(tr("Frequency"), m_frequency);
    root->addLayout(form);

    m_ingredientLayout = new QVBoxLayout();
    root->addLayout(m_ingredientLayout);

    auto* addButton = new QPushButton(tr("Add ingredient"), this);
    connect(addButton, &QPushButton::clicked, this, &ZootechRationRegistrationForm::addIngredient);
    root->addWidget(addButton);

    addIngredient();
}

void ZootechRationRegistrationForm::addIngredient()
{
    auto* row = new ZootechIngredientRow(this);
    connect(row, &ZootechIngredientRow::removeRequested,
            this, [this, row] { removeIngredient(row); });

    m_ingredientLayout->addWidget(row);
    m_ingredientRows.append(row);
}

void ZootechRationRegistrationForm::removeIngredient(ZootechIngredientRow* row)
{
    m_ingredientRows.removeAll(row);
    m_ingredientLayout->removeWidget(row);
    delete row;
}

QString ZootechRationRegistrationForm::name() const { return m_name->text(); }
QString ZootechRationRegistrationForm::frequency() const { return m_frequency->text(); }

QList<ZootechData::RationIngredient> ZootechRationRegistrationForm::ingredients() const
{
    QList<ZootechData::RationIngredient> result;
    for (const ZootechIngredientRow* row : m_ingredientRows) {
        const int value = row->amount();
        const QString selectedUnit = row->unit();
        result.append({row->name(),
                       QStringLiteral("%1 %2").arg(value).arg(selectedUnit),
                       value,
                       selectedUnit});
    }
    return result;
}
