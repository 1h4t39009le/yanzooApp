#pragma once

#include <QDate>
#include <QList>
#include <QWidget>

#include "Core/Entities/Employee.hpp"
#include "Core/Entities/Ids.hpp"
#include "Core/Entities/MedEventType.hpp"
#include "ZootechData.hpp"

class QComboBox;
class QDateEdit;
class QLineEdit;
class QSpinBox;
class QVBoxLayout;
class ZootechIngredientRow;

// Формы центральной области ZootechActionDialog. После OK MainWidget
// забирает из них выбранные значения и вызывает команду сессии.

class ZootechRationForm : public QWidget
{
    Q_OBJECT

public:
    explicit ZootechRationForm(QWidget* parent = nullptr);

    void setRations(const QList<ZootechData::RationInfo>& rations);
    int selectedRationId() const;

private:
    QComboBox* m_combo{nullptr};
};

class ZootechMoveForm : public QWidget
{
    Q_OBJECT

public:
    explicit ZootechMoveForm(QWidget* parent = nullptr);

    void setEnclosures(const QList<ZootechData::EnclosureInfo>& enclosures);
    int selectedEnclosureId() const;

private:
    QComboBox* m_combo{nullptr};
};

class ZootechExitForm : public QWidget
{
    Q_OBJECT

public:
    explicit ZootechExitForm(QWidget* parent = nullptr);
};

class ZootechMedEventForm : public QWidget
{
    Q_OBJECT

public:
    explicit ZootechMedEventForm(QWidget* parent = nullptr);

    void setVets(const QList<Employee>& vets);

    EmployeeId vetId() const;
    MedEventType type() const;

private:
    QComboBox* m_vets{nullptr};
    QComboBox* m_types{nullptr};
};

class ZootechAdmissionForm : public QWidget
{
    Q_OBJECT

public:
    explicit ZootechAdmissionForm(QWidget* parent = nullptr);

    void setEnclosures(const QList<ZootechData::EnclosureInfo>& enclosures);
    void setRations(const QList<ZootechData::RationInfo>& rations);

    QString nickname() const;
    QString species() const;
    QString gender() const;
    QDate birthDate() const;
    int enclosureId() const;
    int rationId() const;

private:
    QLineEdit* m_nickname{nullptr};
    QLineEdit* m_species{nullptr};
    QComboBox* m_gender{nullptr};
    QDateEdit* m_birthDate{nullptr};
    QComboBox* m_enclosure{nullptr};
    QComboBox* m_ration{nullptr};
};

class ZootechEnclosureForm : public QWidget
{
    Q_OBJECT

public:
    explicit ZootechEnclosureForm(QWidget* parent = nullptr);

    QString name() const;
    QString type() const;
    int capacity() const;

private:
    QLineEdit* m_name{nullptr};
    QComboBox* m_type{nullptr};
    QSpinBox* m_capacity{nullptr};
};

class ZootechRationRegistrationForm : public QWidget
{
    Q_OBJECT

public:
    explicit ZootechRationRegistrationForm(QWidget* parent = nullptr);

    QString name() const;
    QString frequency() const;
    QList<ZootechData::RationIngredient> ingredients() const;

private slots:
    void addIngredient();

private:
    void removeIngredient(ZootechIngredientRow* row);

private:
    QLineEdit* m_name{nullptr};
    QLineEdit* m_frequency{nullptr};
    QVBoxLayout* m_ingredientLayout{nullptr};
    QList<ZootechIngredientRow*> m_ingredientRows;
};
