#include "MainPage.hpp"
#include "ui_MainPage.h"

#include <QLayout>
#include <QMessageBox>
#include <QVBoxLayout>

#include "Login.hpp"
#include "Roles/Keeper/MainWidget.hpp"
#include "Language/LanguageManager.hpp"
#include "Theme/ThemeManager.hpp"
#include "Core/Session/AuthSession.hpp"
#include "Core/Session/EmployeeSession.hpp"
#include "Core/Session/KeeperSession.hpp"

MainPage::MainPage(QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::MainPage>())
{
    ui->setupUi(this);

    // Страница роли создаётся только после логина и удаляется при выходе.
    auto *roleLayout = new QVBoxLayout(ui->roleHost);
    roleLayout->setContentsMargins(0, 0, 0, 0);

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
            this, &MainPage::onLoginRequested);
}

MainPage::~MainPage() = default;

void MainPage::setSession(AuthSession *session)
{
    if (m_auth == session) {
        return;
    }

    if (m_auth) {
        disconnect(m_auth, nullptr, this, nullptr);
    }

    m_auth = session;
    if (!m_auth) {
        return;
    }

    connect(m_auth, &AuthSession::signedIn,
            this, &MainPage::onSignedIn);
    connect(m_auth, &Session::errorOccurred,
            this, &MainPage::onSessionError);
}

void MainPage::onSignedIn(EmployeeSession *session)
{
    ui->loginPage->setLoginInProgress(false);
    ui->loginPage->resetForm();
    setSessionUiVisible(true);

    m_employee = session;
    connect(session, &Session::errorOccurred,
            this, &MainPage::onSessionError);

    if (m_rolePage) {
        ui->roleHost->layout()->removeWidget(m_rolePage);
        m_rolePage->setParent(nullptr);
        m_rolePage->deleteLater();
        m_rolePage = nullptr;
    }

    // v2 пока поддерживает только роль кипера: создаём только её страницу.
    if (auto *keeper = qobject_cast<KeeperSession *>(session)) {
        auto *page = new KeeperMainWidget(ui->roleHost);
        ui->roleHost->layout()->addWidget(page);
        m_rolePage = page;
        page->setSession(keeper);
        ui->roleStack->setCurrentWidget(ui->roleHost);
    } else {
        ui->roleStack->setCurrentWidget(ui->welcomePage);
    }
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

void MainPage::onLoginRequested(const QString &login)
{
    if (!m_auth) {
        return;
    }

    ui->loginPage->setLoginInProgress(true);
    m_auth->signIn(login);
}

void MainPage::onSignOutClicked()
{
    if (auto *keeperPage = qobject_cast<KeeperMainWidget *>(m_rolePage)) {
        keeperPage->setSession(nullptr);
    }
    if (m_rolePage) {
        ui->roleHost->layout()->removeWidget(m_rolePage);
        m_rolePage->setParent(nullptr);
        m_rolePage->deleteLater();
        m_rolePage = nullptr;
    }

    if (m_employee) {
        m_employee->signOut();   // сам удалится через deleteLater()
        m_employee = nullptr;
    }

    setSessionUiVisible(false);
    ui->loginPage->resetForm();
    ui->roleStack->setCurrentWidget(ui->loginPage);
}

void MainPage::setSessionUiVisible(bool visible)
{
    ui->profileCard->setVisible(visible);
    ui->signOutButton->setVisible(visible);
}
