#include "userwidget.h"
#include "ui_userwidget.h"

userwidget::userwidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::userwidget)
{
    ui->setupUi(this);
}

userwidget::~userwidget()
{
    delete ui;
}
