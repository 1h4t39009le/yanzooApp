#pragma once

#include <QString>

#include "Widgets/TrWidget.hpp"

// Форма действия, вставляемая в ActionDialog.
class ActionForm : public TrWidget
{
    Q_OBJECT

public:
    explicit ActionForm(QWidget* parent = nullptr)
        : TrWidget(parent)
    {}
    ~ActionForm() override = default;

    void retranslateUi() override {}

    virtual QString actionDetailed() const = 0;
    virtual QString actionShort() const = 0;
};
