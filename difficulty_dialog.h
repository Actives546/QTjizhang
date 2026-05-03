#ifndef DIFFICULTY_DIALOG_H
#define DIFFICULTY_DIALOG_H

#include <QDialog>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include "snake_types.h"

class DifficultyDialog : public QDialog {
    Q_OBJECT

private:
    QComboBox* difficultyComboBox;
    Difficulty selectedDifficulty;

public:
    DifficultyDialog(QWidget* parent = nullptr) : QDialog(parent) {
        setWindowTitle(tr("选择难度"));
        setMinimumSize(300, 150);
        
        QVBoxLayout* mainLayout = new QVBoxLayout(this);
        
        QLabel* titleLabel = new QLabel(tr("请选择游戏难度:"));
        titleLabel->setFont(QFont("Arial", 14, QFont::Bold));
        titleLabel->setAlignment(Qt::AlignCenter);
        mainLayout->addWidget(titleLabel);
        
        difficultyComboBox = new QComboBox();
        difficultyComboBox->addItem(tr("简单"), QVariant::fromValue(Easy));
        difficultyComboBox->addItem(tr("中等"), QVariant::fromValue(Medium));
        difficultyComboBox->addItem(tr("困难"), QVariant::fromValue(Hard));
        difficultyComboBox->setFont(QFont("Arial", 12));
        difficultyComboBox->setCurrentIndex(1);
        mainLayout->addWidget(difficultyComboBox);
        
        QLabel* descriptionLabel = new QLabel(tr("简单: 速度慢, 蛇身短\n中等: 默认设置\n困难: 速度快, 蛇初始长度5段"));
        descriptionLabel->setFont(QFont("Arial", 10));
        descriptionLabel->setAlignment(Qt::AlignCenter);
        mainLayout->addWidget(descriptionLabel);
        
        QHBoxLayout* buttonLayout = new QHBoxLayout();
        
        QPushButton* okButton = new QPushButton(tr("开始游戏"));
        okButton->setFont(QFont("Arial", 12));
        connect(okButton, &QPushButton::clicked, this, &DifficultyDialog::onOkClicked);
        buttonLayout->addWidget(okButton);
        
        QPushButton* cancelButton = new QPushButton(tr("取消"));
        cancelButton->setFont(QFont("Arial", 12));
        connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
        buttonLayout->addWidget(cancelButton);
        
        mainLayout->addLayout(buttonLayout);
        
        selectedDifficulty = Medium;
    }

    Difficulty getSelectedDifficulty() const {
        return selectedDifficulty;
    }

private slots:
    void onOkClicked() {
        selectedDifficulty = difficultyComboBox->currentData().value<Difficulty>();
        accept();
    }
};

#endif
