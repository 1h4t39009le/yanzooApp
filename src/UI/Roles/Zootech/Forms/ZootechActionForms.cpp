#include "ZootechActionForms.hpp"

#include <QComboBox>
#include <QDateEdit>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

namespace {

QComboBox* unitCombo(QWidget* parent)
{
    auto* combo = new QComboBox(parent);
    combo->setObjectName(QStringLiteral("unit"));
    combo->addItems({QStringLiteral("кг"), QStringLiteral("г"), QStringLiteral("л"),
                     QStringLiteral("мл"), QStringLiteral("шт")});
    return combo;
}

} // namespace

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
    auto* row = new QWidget(this);
    auto* layout = new QHBoxLayout(row);
    layout->setContentsMargins(0, 0, 0, 0);

    auto* feedName = new QLineEdit(row);
    feedName->setObjectName(QStringLiteral("feedName"));
    feedName->setPlaceholderText(tr("Ingredient"));

    auto* amount = new QSpinBox(row);
    amount->setObjectName(QStringLiteral("amount"));
    amount->setRange(1, 100000);

    layout->addWidget(feedName);
    layout->addWidget(amount);
    layout->addWidget(unitCombo(row));

    m_ingredientLayout->addWidget(row);
    m_ingredientRows.append(row);
}

QString ZootechRationRegistrationForm::name() const { return m_name->text(); }
QString ZootechRationRegistrationForm::frequency() const { return m_frequency->text(); }

QList<ZootechData::RationIngredient> ZootechRationRegistrationForm::ingredients() const
{
    QList<ZootechData::RationIngredient> result;
    for (QWidget* row : m_ingredientRows) {
        const auto feedName = row->findChild<QLineEdit*>(QStringLiteral("feedName"));
        const auto amount = row->findChild<QSpinBox*>(QStringLiteral("amount"));
        const auto unit = row->findChild<QComboBox*>(QStringLiteral("unit"));
        if (feedName && amount && unit) {
            const int value = amount->value();
            const QString selectedUnit = unit->currentText();
            result.append({feedName->text(),
                           QStringLiteral("%1 %2").arg(value).arg(selectedUnit),
                           value,
                           selectedUnit});
        }
    }
    return result;
}
