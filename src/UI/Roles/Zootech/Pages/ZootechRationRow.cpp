#include "ZootechRationRow.hpp"
#include "ui_ZootechRationRow.h"

ZootechRationRow::ZootechRationRow(const ZootechData::RationIngredient& ingredient,
                                   QWidget* parent)
    : QWidget(parent)
    , ui(std::make_unique<Ui::ZootechRationRow>())
{
    ui->setupUi(this);
    ui->nameLabel->setText(QStringLiteral("• %1").arg(ingredient.name));
    ui->amountLabel->setText(ingredient.amountWithUnit);
}

ZootechRationRow::~ZootechRationRow() = default;
