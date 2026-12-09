#pragma once

#include <QWidget>
#include <memory>

#include "KeeperData.hpp"

namespace Ui {
class RationRow;
}

class RationRow : public QWidget
{
    Q_OBJECT

public:
    explicit RationRow(const KeeperData::RationIngredient &ingredient,
                       QWidget *parent = nullptr);
    ~RationRow() override;

private:
    std::unique_ptr<Ui::RationRow> ui;
};
