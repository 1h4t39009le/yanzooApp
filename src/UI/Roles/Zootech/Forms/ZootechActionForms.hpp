#pragma once

#include <QList>
#include <QWidget>

#include "ZootechData.hpp"

class QComboBox;

// Формы центральной области ZootechActionDialog. После OK MainWidget
// забирает из них выбранные значения и вызывает команду сессии.
// Дата/время больше не показываются: их определяет БД.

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
