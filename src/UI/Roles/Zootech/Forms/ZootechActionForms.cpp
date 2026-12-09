#include "ZootechActionForms.hpp"

#include <QComboBox>
#include <QFormLayout>
#include <QLabel>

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
