#include <QApplication>
#include <QSqlDatabase>
#include <QStyleFactory>
#include <QString>

#include "Language/LanguageManager.hpp"
#include "Theme/ThemeManager.hpp"
#include "UI/Main/MainWindow.hpp"

// Новое ядро (v2): подключение и зависимости создаём здесь.
#include "Core/Session/AuthSession.hpp"
#include "Core/Sql/DbConnection.hpp"
#include "Core/Sql/Repo/SqlAuthRepo.hpp"
#include "Core/Sql/SqlSessionFactory.hpp"

// Пока UI работает на v1.
#include "Core/v1/UserSession.hpp"

int main(int argc, char *argv[])
{
    Q_INIT_RESOURCE(assetsLib_icons);
    Q_INIT_RESOURCE(assetsLib_themes);
    Q_INIT_RESOURCE(assetsLib_fonts);
    Q_INIT_RESOURCE(assetsLib_translations);
	
    QApplication app(argc, argv);
	
    QApplication::setApplicationName(QStringLiteral("yanzoo App"));
    QApplication::setOrganizationName(QStringLiteral("yanek755"));
	
    QApplication::setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
	
    ThemeManager::instance().applyTheme(ThemeManager::Light);
    LanguageManager::instance().applySystemLanguage();

    // v2: отдельное имя соединения, чтобы не конфликтовать с v1 UserSession.
    auto v2Database = QSqlDatabase::addDatabase("QODBC", "YanZooV2Connection");
    v2Database.setDatabaseName(
        "DRIVER={ODBC Driver 17 for SQL Server};"
        "SERVER=.\\SQLEXPRESS;"
        "DATABASE=YanZoo;"
        "Trusted_Connection=yes;"
        "TrustServerCertificate=yes;"
    );

    DbConnection coreDb(v2Database);
    SqlAuthRepo authRepo(&coreDb);
    SqlSessionFactory sessionFactory(&coreDb);
    AuthSession authSession(&authRepo, &sessionFactory);
    // TODO: перевести MainPage на AuthSession::signIn / signedIn и убрать v1.

    // v1 остаётся подключённым к UI до миграции страниц.
    UserSession coreSession;

    MainWindow window(&coreSession);
    window.show();
	
    return app.exec();
}
