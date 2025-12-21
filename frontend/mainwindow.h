#include <QGridLayout>
#include <QLabel>
#include <QMainWindow>
#include <QPushButton>

#include "calc.h"
enum Operations {
  NONE,
  ADDITION,
  SUBTRACTION,
  MULTIPLICATION,
  DIVISION,
  DECIMAL,
  EQUALS
};
class MainWindow : public QMainWindow {
  Q_OBJECT
 public:
  MainWindow(QWidget* parent = nullptr);

 private:
  QPushButton* m_keypadButtons[16];
  QLabel* m_label;
  Operations m_nextOperation;
  int m_buffer;
  void setButtonsInKeypad(QGridLayout* keypadGrid);
  void setOperationKeysText(QString* buttonTextString, const int& row);
  void setLastRowKeypadText(QString* buttonTextStringt, const int& col);
  void setNumericKeysText(const int& row, const int& col, int* buttonText,
                          QString* buttonTextString);
  void connectButtons(QPushButton *button);
  void setBuffer(QPushButton* button);
  void performActionOnAcc();
  void setNextOperationOnButtonClick(QPushButton* button);
  void performOperationAndClearNextOperation();

 private slots:
  void setNumber();
  void setOperations();
};