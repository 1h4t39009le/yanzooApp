#include "ZootechRationRow.hpp"
#include "ui_ZootechRationRow.h"

ZootechRationRow::ZootechRationRow(const ZootechData::RationIngredient& ingredient,
                                   QWidget* parent)
    : QWidget(parent)
    , ui(std::make_unique<Ui::ZootechRationRow>())
{
    ui->setupUi(this);
    ui->nameLabel->setText(QStringLiteral("• %1").arg(ingredient.name));
    ui->amountLabel->setText(
        QStringLiteral("%1 %2").arg(ingredient.amount).arg(ingredient.unit));
}

ZootechRationRow::~ZootechRationRow() = default;
