#include "calc.h"
#define ERR_CODE -99999999
int Calc::m_acc = 0;
void Calc::add(int num) { m_acc = m_acc + num; }

void Calc::sub(int num) { m_acc = m_acc - num; }

void Calc::mul(int num) { m_acc = m_acc * num; }

void Calc::div(int num) {
  if (num == 0) {
    m_acc = ERR_CODE;
  }
  m_acc = m_acc / num;
}

int Calc::addLocal(int a, int b) { return a + b; }

int Calc::subLocal(int a, int b) { return a - b; }

int Calc::mulLocal(int a, int b) { return a * b; }

int Calc::divLocal(int a, int b) {
  if (b == 0) {
    return ERR_CODE;
  }
  return a / b;
}

int Calc::getAcc() { return m_acc; }

void Calc::setAcc(int num) { m_acc = num; }
