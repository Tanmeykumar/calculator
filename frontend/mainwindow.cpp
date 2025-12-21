#include "mainwindow.h"

#include <QDebug>
#include <QVBoxLayout>
MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
  m_nextOperation = NONE;
  m_buffer = 0;
  QWidget* centralWidget = new QWidget(this);
  setCentralWidget(centralWidget);

  QLabel* label = new QLabel("This is calculator");

  m_label = new QLabel(QString::number(Calc::getAcc()));

  QGridLayout* keypadGrid = new QGridLayout();
  setButtonsInKeypad(keypadGrid);
  QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
  mainLayout->addWidget(label);
  mainLayout->addWidget(m_label);
  mainLayout->addLayout(keypadGrid);
}

void MainWindow::setButtonsInKeypad(QGridLayout* keypadGrid) {
  int buttonText = 0;
  for (int row = 0; row < 4; row++) {
    for (int col = 0; col < 4; col++) {
      QString buttonTextString;
      if (col != 3) {
        setNumericKeysText(row, col, &buttonText, &buttonTextString);
      } else {
        // Last Column of the keypad
        setOperationKeysText(&buttonTextString, row);
      }
      int index = row * 4 + col;
      m_keypadButtons[index] = new QPushButton(buttonTextString);
      keypadGrid->addWidget(m_keypadButtons[index], row, col);
      // Connect buttons to their functionalities
      connectButtons(m_keypadButtons[index]);
    }
  }
}
void MainWindow::setOperationKeysText(QString* buttonTextString,
                                      const int& row) {
  if (row == 0) {
    *buttonTextString = "+";
  } else if (row == 1) {
    *buttonTextString = "-";
  } else if (row == 2) {
    *buttonTextString = "X";
  } else if (row == 3) {
    *buttonTextString = "/";
  }
}

void MainWindow::setLastRowKeypadText(QString* buttonTextString,
                                      const int& col) {
  if (col == 0) {
    *buttonTextString = ".";
  } else if (col == 1) {
    *buttonTextString = "0";
  } else if (col == 2) {
    *buttonTextString = "=";
  }
}

void MainWindow::setNumericKeysText(const int& row, const int& col,
                                    int* buttonText,
                                    QString* buttonTextString) {
  if (row == 3) {
    // Keys . 0 =
    setLastRowKeypadText(buttonTextString, col);
  } else {
    // Key 1 to 9
    (*buttonText)++;
    *buttonTextString = QString::number(*buttonText);
  }
}

void MainWindow::connectButtons(QPushButton* button) {
  QString btnText = button->text();
  bool ok;
  int num = btnText.toInt(&ok);
  if (ok) {
    if (num >= 0 && num <= 9) {
      QObject::connect(button, SIGNAL(clicked()), this, SLOT(setNumber()));
    }
  } else {
    QObject::connect(button, SIGNAL(clicked()), this, SLOT(setOperations()));
  }
}
void MainWindow::setOperations() {
  QPushButton* button = qobject_cast<QPushButton*>(sender());
  if (button->text() == "=") {
    performOperationAndClearNextOperation();
  } else {
    setNextOperationOnButtonClick(button);
  }
}
void MainWindow::performOperationAndClearNextOperation() {
  if (m_nextOperation == ADDITION) {
    Calc::add(m_buffer);
  } else if (m_nextOperation == SUBTRACTION) {
    Calc::sub(m_buffer);
  } else if (m_nextOperation == MULTIPLICATION) {
    Calc::mul(m_buffer);
  } else if (m_nextOperation == DIVISION) {
    Calc::div(m_buffer);
  }
  m_buffer = 0;
  m_nextOperation = NONE;
  m_label->setText(QString::number(Calc::getAcc()));
}
void MainWindow::setNextOperationOnButtonClick(QPushButton* button) {
  if (button->text() == "+") {
    m_nextOperation = ADDITION;
  } else if (button->text() == "-") {
    m_nextOperation = SUBTRACTION;
  } else if (button->text() == "X") {
    m_nextOperation = MULTIPLICATION;
  } else if (button->text() == "/") {
    m_nextOperation = DIVISION;
  }
  Calc::setAcc(m_buffer);
  m_buffer = 0;
}
void MainWindow::setNumber() {
  QPushButton* button = qobject_cast<QPushButton*>(sender());
  if (!button) return;
  if (m_nextOperation == NONE) {
    setBuffer(button);
    m_label->setText(QString::number(m_buffer));
  } else {
    setBuffer(button);
    performActionOnAcc();
  }
}
void MainWindow::setBuffer(QPushButton* button) {
  QString btnText = button->text();
  bool ok;
  int num = btnText.toInt(&ok);
  if (m_buffer == 0) {
    m_buffer = num;
  } else {
    m_buffer = m_buffer * 10 + num;
  }
}
void MainWindow::performActionOnAcc() {
  int acc = Calc::getAcc();
  if (m_nextOperation == ADDITION) {
    m_label->setText(
        QString::number(Calc::addLocal(acc, m_buffer)));  // for addition
  } else if (m_nextOperation == SUBTRACTION) {
    m_label->setText(
        QString::number(Calc::subLocal(acc, m_buffer)));  // for subtraction
  } else if (m_nextOperation == MULTIPLICATION) {
    m_label->setText(
        QString::number(Calc::mulLocal(acc, m_buffer)));  // for multiplication
  } else if (m_nextOperation == DIVISION) {
    m_label->setText(
        QString::number(Calc::divLocal(acc, m_buffer)));  // for division
  }
}
