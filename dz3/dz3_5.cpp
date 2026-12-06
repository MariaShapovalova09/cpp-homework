// ресурс - принтер в лаборатории, PrinterGuard захватывает его в конструкторе и освобождает в деструкторе
// мое расширение - метод rename меняет имя ресурса
// во втором сценарии released печатается раньше error, значит деструктор сработал при исключении, потом free

#include <iostream>
#include <stdexcept>
#include <string>

class PrinterGuard {
  std::string name_;
  bool acquired_;

public:
  static int active;

  PrinterGuard(std::string name) : name_(name), acquired_(true) {
    active++;
    std::cout << "acquired " << name_ << '\n';
  }

  ~PrinterGuard() {
    acquired_ = false;
    active--;
    std::cout << "released " << name_ << '\n';
  }

  PrinterGuard(const PrinterGuard&) = delete;

  void use() {
    std::cout << "using " << name_ << '\n';
  }

  void rename(std::string newName) {
    name_ = newName;
  }
};

int PrinterGuard::active = 0;

void printState() {
  if (PrinterGuard::active == 0) {
    std::cout << "free\n";
  } else {
    std::cout << "busy\n";
  }
}

int main() {
  {
    PrinterGuard guard("lab-printer");
    guard.use();
  }
  printState();

  try {
    PrinterGuard guard("lab-printer");
    throw std::runtime_error("simulated failure");
  } catch (std::exception& e) {
    std::cout << "error: " << e.what() << '\n';
  }
  printState();

  {
    PrinterGuard guard("lab-printer");
    guard.rename("lab-printer-2");
    guard.use();
  }
  printState();

  return 0;
}
