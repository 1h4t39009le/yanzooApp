#pragma once
#include <QWidget>
#include "Core/Entities/Ration.hpp"
class QLineEdit; class QSpinBox;
class RationRegistrationPage : public QWidget {
    Q_OBJECT
public: explicit RationRegistrationPage(QWidget* parent=nullptr);
signals: void registerRequested(const QString& name,const QString& frequency,const QList<RationIngredient>& ingredients);
private slots: void onRegister();
private: QLineEdit* m_name; QLineEdit* m_frequency; QLineEdit* m_feed; QSpinBox* m_amount; QLineEdit* m_unit;
};