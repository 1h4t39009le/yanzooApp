#pragma once

#include <QDate>
#include <QList>
#include <QWidget>
#include <memory>

#include "Core/Entities/Employee.hpp"
#include "Core/Entities/Ids.hpp"
#include "Core/Entities/MedEventType.hpp"
#include "Widgets/ActionForm.hpp"
#include "ZootechData.hpp"

namespace Ui {
class ZootechRationForm;
class ZootechMoveForm;
class ZootechExitForm;
class ZootechMedEventForm;
class ZootechAdmissionForm;
class ZootechEnclosureForm;
class ZootechRationRegistrationForm;
} // namespace Ui

class ZootechIngredientRow;

// Формы центральной области ActionDialog. После OK MainWidget
// забирает из них выбранные значения и вызывает команду сессии.

class ZootechRationForm : public ActionForm
{
    Q_OBJECT

public:
    explicit ZootechRationForm(QWidget* parent = nullptr);
    ~ZootechRationForm() override;

    QString actionDetailed() const override;
    QString actionShort() const override;

    void setRations(const QList<ZootechData::RationInfo>& rations);
    int selectedRationId() const;

protected:
    void retranslateUi() override;

private:
    std::unique_ptr<Ui::ZootechRationForm> ui;
};

class ZootechMoveForm : public ActionForm
{
    Q_OBJECT

public:
    explicit ZootechMoveForm(QWidget* parent = nullptr);
    ~ZootechMoveForm() override;

    QString actionDetailed() const override;
    QString actionShort() const override;

    void setEnclosures(const QList<ZootechData::EnclosureInfo>& enclosures);
    int selectedEnclosureId() const;

protected:
    void retranslateUi() override;

private:
    std::unique_ptr<Ui::ZootechMoveForm> ui;
};

class ZootechExitForm : public ActionForm
{
    Q_OBJECT

public:
    explicit ZootechExitForm(QWidget* parent = nullptr);
    ~ZootechExitForm() override;

    QString actionDetailed() const override;
    QString actionShort() const override;

protected:
    void retranslateUi() override;

private:
    std::unique_ptr<Ui::ZootechExitForm> ui;
};

class ZootechMedEventForm : public ActionForm
{
    Q_OBJECT

public:
    explicit ZootechMedEventForm(QWidget* parent = nullptr);
    ~ZootechMedEventForm() override;

    QString actionDetailed() const override;
    QString actionShort() const override;

    void setVets(const QList<Employee>& vets);

    EmployeeId vetId() const;
    MedEventType type() const;

protected:
    void retranslateUi() override;

private:
    std::unique_ptr<Ui::ZootechMedEventForm> ui;
};

class ZootechAdmissionForm : public ActionForm
{
    Q_OBJECT

public:
    explicit ZootechAdmissionForm(QWidget* parent = nullptr);
    ~ZootechAdmissionForm() override;

    QString actionDetailed() const override;
    QString actionShort() const override;

    void setEnclosures(const QList<ZootechData::EnclosureInfo>& enclosures);
    void setRations(const QList<ZootechData::RationInfo>& rations);

    QString nickname() const;
    QString species() const;
    QString gender() const;
    QDate birthDate() const;
    int enclosureId() const;
    int rationId() const;

protected:
    void retranslateUi() override;

private:
    std::unique_ptr<Ui::ZootechAdmissionForm> ui;
};

class ZootechEnclosureForm : public ActionForm
{
    Q_OBJECT

public:
    explicit ZootechEnclosureForm(QWidget* parent = nullptr);
    ~ZootechEnclosureForm() override;

    QString actionDetailed() const override;
    QString actionShort() const override;

    QString name() const;
    QString type() const;
    int capacity() const;

protected:
    void retranslateUi() override;

private:
    std::unique_ptr<Ui::ZootechEnclosureForm> ui;
};

class ZootechRationRegistrationForm : public ActionForm
{
    Q_OBJECT

public:
    explicit ZootechRationRegistrationForm(QWidget* parent = nullptr);
    ~ZootechRationRegistrationForm() override;

    QString actionDetailed() const override;
    QString actionShort() const override;

    QString name() const;
    QString frequency() const;
    QList<ZootechData::RationIngredient> ingredients() const;

protected:
    void retranslateUi() override;

private slots:
    void addIngredient();

private:
    void removeIngredient(ZootechIngredientRow* row);

private:
    std::unique_ptr<Ui::ZootechRationRegistrationForm> ui;
    QList<ZootechIngredientRow*> m_ingredientRows;
};
