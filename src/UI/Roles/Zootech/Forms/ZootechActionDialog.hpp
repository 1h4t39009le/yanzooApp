#pragma once

#include <QDialog>
#include <QEvent>
#include <memory>

class QPushButton;

namespace Ui {
class ZootechActionDialog;
}

// Единая «рамка» для всех небольших форм действий/регистрации.
// В центр вставляется любой виджет-форма; кнопки OK/Отмена общие.
class ZootechActionDialog : public QDialog
{
public:
    explicit ZootechActionDialog(QWidget* parent = nullptr);
    ~ZootechActionDialog() override;

    void setTitle(const QString& title);
    void setOkText(const QString& text);
    void setWidget(QWidget* widget);
    QWidget* widget() const { return m_content; }

protected:
    void changeEvent(QEvent* event) override;

private:
    std::unique_ptr<Ui::ZootechActionDialog> ui;
    QWidget* m_content{nullptr};
    QPushButton* m_okButton{nullptr};
};
