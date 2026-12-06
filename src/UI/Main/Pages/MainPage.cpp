#include "MainPage.hpp"
#include "ui_MainPage.h"

#include <QMessageBox>

#include "Login.hpp"
#include "Roles/Keeper/MainWidget.hpp"
#include "Roles/Vet/MainWidget.hpp"
#include "Roles/Zootech/MainWidget.hpp"
#include "Language/LanguageManager.hpp"
#include "Theme/ThemeManager.hpp"
#include "Core/Session/AuthSession.hpp"
#include "Core/Session/EmployeeSession.hpp"
#include "Core/Session/KeeperSession.hpp"
#include "Core/Session/VetSession.hpp"
#include "Core/Session/ZootechSession.hpp"

MainPage::MainPage(AuthSession *auth, QWidget *parent)
    : TrWidget(parent)
    , ui(std::make_unique<Ui::MainPage>())
    , m_auth(auth)
{
    ui->setupUi(this);

//Buttons
    connect(ui->themeButton, &QPushButton::toggled,
            this, &MainPage::onThemeButtonToggled);
    connect(ui->langButton, &QPushButton::clicked,
            this, &MainPage::onLanguageButtonClicked);
    connect(ui->signOutButton, &QPushButton::clicked,
            this, &MainPage::onSignOutRequested);

//LoginPage
    connect(ui->loginPage, &Login::loginRequested,
            this, &MainPage::onSignInRequested);

//AuthSession
    if (m_auth) {
        connect(m_auth, &AuthSession::signedIn,
                this, &MainPage::onSignedIn);
        connect(m_auth, &AuthSession::errorOccurred,
                this, &MainPage::onSessionError);
    }
	
	setSessionPage(ui->loginPage, false);
}

MainPage::~MainPage() = default;

void MainPage::onSignedIn(EmployeeSession *session)
{
    if (m_employee || !session) {
        return;
    }

    m_employee = session;
//EmployeeSession
    connect(session, &EmployeeSession::errorOccurred,
            this, &MainPage::onSessionError);
    connect(session, &EmployeeSession::signedOut,
            this, &MainPage::onSignedOut);

    if (auto *keeper = qobject_cast<KeeperSession *>(session)) {
        m_rolePage = new KeeperMainWidget(keeper, this);
        ui->roleStack->insertWidget(2, m_rolePage);
    } else if (auto *vet = qobject_cast<VetSession *>(session)) {
        m_rolePage = new VetMainWidget(vet, this);
        ui->roleStack->insertWidget(2, m_rolePage);
    } else if (auto *zootech = qobject_cast<ZootechSession *>(session)) {
        m_rolePage = new ZootechMainWidget(zootech, this);
        ui->roleStack->insertWidget(2, m_rolePage);
    }
	setSessionPage(m_rolePage ? m_rolePage : ui->welcomePage);
}

void MainPage::onSignedOut()
{
    if (!m_employee) {
        return;
    }

    disconnect(m_employee, nullptr, this, nullptr);
    m_employee = nullptr;

    if (m_rolePage) {
        ui->roleStack->removeWidget(m_rolePage);
        m_rolePage->deleteLater();
        m_rolePage = nullptr;
    }

    setSessionPage(ui->loginPage, false);
}

void MainPage::setSessionPage(QWidget *page, bool showSessionUi)
{
    ui->loginPage->resetForm();
    setSessionUiVisible(showSessionUi);
    ui->roleStack->setCurrentWidget(page);
}

void MainPage::onSessionError(const QString &message)
{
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
    m_auth->signIn(login);
}

void MainPage::onSignOutRequested()
{
	if(!m_employee){
		return;
	}
    m_employee->signOut();
}

void MainPage::setSessionUiVisible(bool visible)
{
    ui->profileCard->setVisible(visible);
    ui->signOutButton->setVisible(visible);
}
