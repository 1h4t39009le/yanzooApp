#pragma once

#include <QWidget>
#include <memory>

#include "ZootechData.hpp"

namespace Ui {
class ZootechRationRow;
}

class ZootechRationRow : public QWidget
{
public:
    explicit ZootechRationRow(const ZootechData::RationIngredient& ingredient,
                              QWidget* parent = nullptr);
    ~ZootechRationRow() override;

private:
    std::unique_ptr<Ui::ZootechRationRow> ui;
};
