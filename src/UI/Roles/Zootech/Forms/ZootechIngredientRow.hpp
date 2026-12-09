#pragma once

#include <QWidget>
#include <memory>

namespace Ui {
class ZootechIngredientRow;
}

// Одна редактируемая строка ингредиента в форме регистрации рациона.
class ZootechIngredientRow : public QWidget
{
    Q_OBJECT

public:
    explicit ZootechIngredientRow(QWidget* parent = nullptr);
    ~ZootechIngredientRow() override;

    QString name() const;
    int amount() const;
    QString unit() const;

signals:
    void removeRequested();

private:
    std::unique_ptr<Ui::ZootechIngredientRow> ui;
};
