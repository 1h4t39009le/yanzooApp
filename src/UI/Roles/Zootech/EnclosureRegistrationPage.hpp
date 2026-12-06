#pragma once
#include <QWidget>
class QComboBox; class QLineEdit; class QSpinBox;
class EnclosureRegistrationPage : public QWidget {
    Q_OBJECT
public: explicit EnclosureRegistrationPage(QWidget* parent=nullptr);
signals: void registerRequested(const QString& name,const QString& type,int capacity);
private slots: void onRegister();
private: QLineEdit* m_name; QComboBox* m_type; QSpinBox* m_capacity;
};