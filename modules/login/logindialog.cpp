#include "logindialog.h"
#include "ui_logindialog.h"
#include <QMessageBox>
#include "database/dbmanager.h"

LoginDialog::LoginDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoginDialog)
{
    ui->setupUi(this);

    // 连接按钮的信号与槽
    connect(ui->pushButton_login, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);
    connect(ui->pushButton_register, &QPushButton::clicked, this, &LoginDialog::onRegisterClicked);
}

LoginDialog::~LoginDialog()
{
    delete ui;
}

QString LoginDialog::username() const
{
    return ui->lineEdit_username->text();
}

QString LoginDialog::password() const
{
    return ui->lineEdit_password->text();
}

void LoginDialog::onLoginClicked()
{
    QString uname = username();
    QString pwd = password();

    if (uname.isEmpty() || pwd.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "用户名和密码不能为空！");
        return;
    }

    int userId;
    if (DbManager::instance().checkUser(uname, pwd, userId)) {
        // 登录成功，可以将 userId 通过某种方式传递给主窗口
        // 这里我们使用 QDialog::Accepted 并携带数据，但 QDialog 只能返回简单值
        // 解决方法：在 MainWindow 中通过获取 LoginDialog 的输入再次查询，或者将 userId 存储到静态变量
        // 简单做法：在 MainWindow 中调用 checkUser，但这里我们保持简单，先 accept()
        // 为了传递 userId，我们可以将 LoginDialog 的指针传递给 MainWindow，或者使用信号
        // 这里我们暂时不做改变，稍后在 MainWindow 中处理
        m_userId = userId;
        accept();
    } else {
        QMessageBox::warning(this, "登录失败", "用户名或密码错误！");
    }
}

void LoginDialog::onRegisterClicked()
{
    QString uname = username();
    QString pwd = password();

    if (uname.isEmpty() || pwd.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "用户名和密码不能为空！");
        return;
    }

    // 调用 DbManager 添加用户
    if (DbManager::instance().addUser(uname, pwd)) {
        QMessageBox::information(this, "注册成功", "用户注册成功，请登录。");
    } else {
        QMessageBox::critical(this, "注册失败", "用户名可能已存在，请重试。");
    }
}
