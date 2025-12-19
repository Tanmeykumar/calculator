#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QLabel>
#include "calc.h"
int main(int argc, char* argv[]) {
  QApplication app(argc, argv);
  QWidget window;
  QVBoxLayout *layout = new QVBoxLayout(&window);
  QLabel *label = new QLabel("Sum is ");
  label->setText(label->text() + QString::number(Calc::add(30, 20)));

  layout->addWidget(label);
  window.resize(300, 300);
  window.show();
  return app.exec();
}