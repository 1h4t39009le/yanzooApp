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
class KeeperMainWidget;

// Вся клиентская часть окна: стек страниц ролей и нижняя панель.
//
// AuthSession живёт в MainPage постоянно: через него выполняется вход.
// EmployeeSession — текущая сессия на экране, живёт от входа до выхода.
class MainPage : public TrWidget
{
    Q_OBJECT

public:
    explicit MainPage(AuthSession *auth, QWidget *parent = nullptr);
    ~MainPage() override;

private slots:
//Session
	void onSessionError(const QString &message);
	void onSignedIn(EmployeeSession *session);
    void onSignedOut();

//Page children
	void onSignInRequested(const QString &login);
    void onSignOutRequested();

//Page ui elems
    void onThemeButtonToggled(bool dark);
    void onLanguageButtonClicked();

protected:
    void retranslateUi() override;

private:
    void setSessionPage(QWidget *page, bool showSessionUi = true);
    void setSessionUiVisible(bool visible);

    AuthSession *m_auth = nullptr;
	
    EmployeeSession *m_employee = nullptr;
    KeeperMainWidget *m_rolePage = nullptr;   // страница роли, живёт от входа до выхода
	
    std::unique_ptr<Ui::MainPage> ui;
};

#endif // MAINPAGE_HPP
