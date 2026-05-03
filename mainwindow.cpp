#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QDoubleValidator>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(tr("极简记账"));
    setMinimumSize(400, 250);
    resize(450, 300);

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(30, 30, 30, 30);

    QGroupBox *inputGroup = new QGroupBox(tr("添加记录"), this);
    QVBoxLayout *inputLayout = new QVBoxLayout(inputGroup);
    inputLayout->setSpacing(10);

    QHBoxLayout *amountLayout = new QHBoxLayout();
    QLabel *amountLabel = new QLabel(tr("金额："), this);
    m_amountEdit = new QLineEdit(this);
    m_amountEdit->setPlaceholderText(tr("请输入金额"));
    m_amountEdit->setValidator(new QDoubleValidator(0, 999999, 2, this));
    amountLayout->addWidget(amountLabel);
    amountLayout->addWidget(m_amountEdit, 1);

    QHBoxLayout *noteLayout = new QHBoxLayout();
    QLabel *noteLabel = new QLabel(tr("备注："), this);
    m_noteEdit = new QLineEdit(this);
    m_noteEdit->setPlaceholderText(tr("请输入备注（可选）"));
    noteLayout->addWidget(noteLabel);
    noteLayout->addWidget(m_noteEdit, 1);

    inputLayout->addLayout(amountLayout);
    inputLayout->addLayout(noteLayout);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();

    m_addButton = new QPushButton(tr("确认添加"), this);
    m_addButton->setMinimumWidth(100);
    connect(m_addButton, &QPushButton::clicked, this, &MainWindow::onAddRecord);
    buttonLayout->addWidget(m_addButton);

    inputLayout->addLayout(buttonLayout);

    mainLayout->addWidget(inputGroup);

    m_statusLabel = new QLabel(this);
    m_statusLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_statusLabel);

    mainLayout->addStretch();
}

MainWindow::~MainWindow()
{
}

void MainWindow::onAddRecord()
{
    QString amountStr = m_amountEdit->text().trimmed();
    QString note = m_noteEdit->text().trimmed();

    if (amountStr.isEmpty()) {
        QMessageBox::information(this, tr("提示"), tr("请输入金额"));
        m_amountEdit->setFocus();
        return;
    }

    bool ok;
    double amount = amountStr.toDouble(&ok);
    if (!ok || amount <= 0) {
        QMessageBox::information(this, tr("提示"), tr("请输入有效的金额"));
        m_amountEdit->setFocus();
        m_amountEdit->selectAll();
        return;
    }

    m_statusLabel->setText(tr("已添加：金额 %1 元，备注：%2")
                               .arg(amount, 0, 'f', 2)
                               .arg(note.isEmpty() ? tr("无") : note));
    m_statusLabel->setStyleSheet("color: green; font-weight: bold;");

    m_amountEdit->clear();
    m_noteEdit->clear();
    m_amountEdit->setFocus();
}
