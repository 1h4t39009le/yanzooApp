#include "RationRow.hpp"
#include "ui_RationRow.h"

RationRow::RationRow(const KeeperData::RationIngredient &ingredient, QWidget *parent)
    : QWidget(parent)
    , ui(std::make_unique<Ui::RationRow>())
{
    ui->setupUi(this);
    ui->nameLabel->setText(QStringLiteral("• %1").arg(ingredient.name));
    ui->amountLabel->setText(ingredient.amountWithUnit);
}

RationRow::~RationRow() = default;
