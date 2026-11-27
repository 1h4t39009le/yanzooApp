#ifndef MAINPAGE_HPP
#define MAINPAGE_HPP

#include <QString>
#include <memory>

#include "Widgets/TrWidget.hpp"

namespace Ui {
class MainPage;
}

class AuthSession;
class EmployeeSession;

// Вся клиентская часть окна: стек страниц ролей и нижняя панель.
//
// Живёт внутри MainWindow как central widget, поэтому наследуется от TrWidget
// и переводится штатным QEvent::LanguageChange — отдельная подписка на
// LanguageManager для интерфейса не нужна.
class MainPage : public TrWidget
{
    Q_OBJECT

public:
    explicit MainPage(QWidget *parent = nullptr);
    ~MainPage() override;

    // Подключает Core v2: авторизация через AuthSession, роль — через signedIn.
    void setSession(AuthSession *session);

private slots:
    void onSignedIn(EmployeeSession *session);
    void onSessionError(const QString &message);
    void onThemeButtonToggled(bool dark);
    void onLanguageButtonClicked();
    void onLoginRequested(const QString &login);
    void onSignOutClicked();

protected:
    void retranslateUi() override;

private:
    void clearRolePage();
    void setSessionUiVisible(bool visible);

    AuthSession *m_auth = nullptr;
    EmployeeSession *m_employee = nullptr;
    QWidget *m_rolePage = nullptr;   // создаётся на логин, удаляется на выход
    std::unique_ptr<Ui::MainPage> ui;
};

#endif // MAINPAGE_HPP
