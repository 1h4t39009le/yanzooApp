#pragma once

#include <QDialog>
#include <QEvent>

// Базовый диалог с автоматическим перевызовом retranslateUi() при смене языка.
class TrDialog : public QDialog
{
    Q_OBJECT

public:
    explicit TrDialog(QWidget* parent = nullptr)
        : QDialog(parent)
    {}

protected:
    void changeEvent(QEvent* event) override
    {
        QDialog::changeEvent(event);
        if (event->type() == QEvent::LanguageChange) {
            retranslateUi();
        }
    }

    virtual void retranslateUi() = 0;
};
