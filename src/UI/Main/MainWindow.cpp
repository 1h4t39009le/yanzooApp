#include "MainWindow.hpp"

#include "Pages/MainPage.hpp"
#include "Core/Session/AuthSession.hpp"

MainWindow::MainWindow(AuthSession *session, QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(u8"yanzoo");
    setMinimumSize(900, 600);
    resize(1100, 700);

    auto *mainPage = new MainPage(this);
    setCentralWidget(mainPage);
    mainPage->setSession(session);
}

MainWindow::~MainWindow() = default;
