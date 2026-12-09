#include "ZootechIngredientRow.hpp"
#include "ui_ZootechIngredientRow.h"

#include <QPushButton>

ZootechIngredientRow::ZootechIngredientRow(QWidget* parent)
    : QWidget(parent)
    , ui(std::make_unique<Ui::ZootechIngredientRow>())
{
    ui->setupUi(this);

    connect(ui->removeButton, &QPushButton::clicked,
            this, &ZootechIngredientRow::removeRequested);
}

ZootechIngredientRow::~ZootechIngredientRow() = default;

QString ZootechIngredientRow::name() const { return ui->feedName->text(); }
int ZootechIngredientRow::amount() const { return ui->amount->value(); }
QString ZootechIngredientRow::unit() const { return ui->unit->currentText(); }
