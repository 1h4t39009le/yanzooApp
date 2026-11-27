#ifndef MAINPAGE_HPP
#define MAINPAGE_HPP

#include <QString>
#include <memory>

#include "Widgets/TrWidget.hpp"

namespace Ui {
class MainPage;
}

class Session;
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

    // Единая точка смены сессии:
    //   AuthSession     — подключение к ядру, живёт всё приложение;
    //   EmployeeSession — сессия, видимая на экране, живёт до signOut;
    //   nullptr         — вернуться на экран входа.
    void setSession(Session *session);

private slots:
    void onSignInRequested(const QString &login);
    void onSignOutClicked();
    void onSessionError(const QString &message);
    void onThemeButtonToggled(bool dark);
    void onLanguageButtonClicked();

protected:
    void retranslateUi() override;

private:
    void setSessionUiVisible(bool visible);

    AuthSession *m_auth = nullptr;
    EmployeeSession *m_employee = nullptr;
    QWidget *m_rolePage = nullptr;   // создаётся на логин, удаляется на выход
    std::unique_ptr<Ui::MainPage> ui;
};

#endif // MAINPAGE_HPP
