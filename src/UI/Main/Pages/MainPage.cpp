#include "MainPage.hpp"
#include "ui_MainPage.h"

#include <QMessageBox>

#include "Login.hpp"
#include "Roles/Keeper/MainWidget.hpp"
#include "Language/LanguageManager.hpp"
#include "Theme/ThemeManager.hpp"
#include "Core/Session/AuthSession.hpp"
#include "Core/Session/EmployeeSession.hpp"
#include "Core/Session/KeeperSession.hpp"
#include "Core/Session/Session.hpp"

MainPage::MainPage(QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::MainPage>())
{
    ui->setupUi(this);

    // Первой в стеке идёт страница входа: элементы сессии (карточка профиля
    // и выход) появляются только после успешной авторизации.
    ui->roleStack->setCurrentWidget(ui->loginPage);
    setSessionUiVisible(false);

    connect(ui->themeButton, &QPushButton::toggled,
            this, &MainPage::onThemeButtonToggled);
    connect(ui->langButton, &QPushButton::clicked,
            this, &MainPage::onLanguageButtonClicked);
    connect(ui->signOutButton, &QPushButton::clicked,
            this, &MainPage::onSignOutClicked);

    // Страница входа сама проверяет ввод и отдаёт логин сигналом.
    connect(ui->loginPage, &Login::loginRequested,
            this, &MainPage::onSignInRequested);
}

MainPage::~MainPage() = default;

void MainPage::setSession(Session *session)
{
    // Ядро: живёт всё приложение, просто подписываемся на его сигналы.
    if (auto *auth = qobject_cast<AuthSession *>(session)) {
        if (m_auth == auth) {
            return;
        }
        setSession(nullptr);   // сбросить предыдущую видимую сессию

        m_auth = auth;
        connect(m_auth, &AuthSession::signedIn,
                this, [this](EmployeeSession *employee) { setSession(employee); });
        connect(m_auth, &Session::errorOccurred,
                this, &MainPage::onSessionError);
        return;
    }

    // Сменяемая сессия: сначала убрать старую страницу и связи.
    if (m_rolePage) {
        ui->roleStack->removeWidget(m_rolePage);
        m_rolePage->setParent(nullptr);
        m_rolePage->deleteLater();
        m_rolePage = nullptr;
    }
    if (m_employee) {
        disconnect(m_employee, nullptr, this, nullptr);
        m_employee = nullptr;
    }

    if (auto *employee = qobject_cast<EmployeeSession *>(session)) {
        m_employee = employee;
        connect(employee, &Session::errorOccurred,
                this, &MainPage::onSessionError);
        connect(employee, &EmployeeSession::signedOut,
                this, [this] { setSession(nullptr); });

        ui->loginPage->setLoginInProgress(false);
        ui->loginPage->resetForm();
        setSessionUiVisible(true);

        // v2 пока поддерживает только роль кипера.
        if (auto *keeper = qobject_cast<KeeperSession *>(employee)) {
            auto *page = new KeeperMainWidget(this);
            ui->roleStack->insertWidget(2, page);
            m_rolePage = page;
            page->setSession(keeper);
            ui->roleStack->setCurrentWidget(page);
        } else {
            ui->roleStack->setCurrentWidget(ui->welcomePage);
        }
        return;
    }

    // nullptr: сессии на экране нет — возвращаем форму входа.
    ui->loginPage->setLoginInProgress(false);
    ui->loginPage->resetForm();
    setSessionUiVisible(false);
    ui->roleStack->setCurrentWidget(ui->loginPage);
}

void MainPage::onSessionError(const QString &message)
{
    ui->loginPage->setLoginInProgress(false);
    QMessageBox::critical(this, tr("Error"), message);
}

void MainPage::retranslateUi()
{
    ui->retranslateUi(this);
}

void MainPage::onThemeButtonToggled(bool dark)
{
    ThemeManager::instance().applyTheme(dark ? ThemeManager::Dark : ThemeManager::Light);
}

void MainPage::onLanguageButtonClicked()
{
    auto &manager = LanguageManager::instance();

    const auto languages = manager.supportedLanguages();
    const int current = languages.indexOf(manager.currentLanguage());
    manager.applyLanguage(languages[(current + 1) % languages.size()]);
}

void MainPage::onSignInRequested(const QString &login)
{
    if (!m_auth) {
        return;
    }

    ui->loginPage->setLoginInProgress(true);
    m_auth->signIn(login);
}

void MainPage::onSignOutClicked()
{
    if (m_employee) {
        m_employee->signOut();   // signedOut сам вызовет setSession(nullptr)
    }
}

void MainPage::setSessionUiVisible(bool visible)
{
    ui->profileCard->setVisible(visible);
    ui->signOutButton->setVisible(visible);
}
