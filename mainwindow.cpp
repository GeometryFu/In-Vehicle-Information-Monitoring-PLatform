#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "modules/login/logindialog.h"
#include "database/dbmanager.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 初始化数据库
    if (!DbManager::instance().initDatabase()) {
        QMessageBox::critical(this, "错误", "数据库初始化失败！");
        return;
    }

    // 显示登录对话框
    LoginDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        int userId = dlg.getUserId();
        // 保存到 MainWindow 的成员变量 m_currentUserId
        m_currentUserId = userId;
        // 还可以获取用户名，如果有需要可以再添加获取用户名的函数
        // 加载该用户的默认车辆等
    } else {
        // 用户取消登录，退出程序
        QApplication::quit();
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}
