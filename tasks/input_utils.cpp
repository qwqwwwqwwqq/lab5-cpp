#include "input_utils.h"

#include <iostream>
#include <limits>

int ReadInt(const std::string& prompt) {
  int value;
  while (true) {
    std::cout << prompt;
    if (std::cin >> value) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return value;
    }
    std::cout << "Ошибка: введите целое число.\n";
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }
}

int ReadIntInRange(const std::string& prompt, int min_val, int max_val) {
  while (true) {
    int value = ReadInt(prompt);
    if (value >= min_val && value <= max_val) {
      return value;
    }
    std::cout << "Ошибка: значение должно быть от " << min_val
              << " до " << max_val << ". Повторите ввод.\n";
  }
}

double ReadDouble(const std::string& prompt) {
  double value;
  while (true) {
    std::cout << prompt;
    if (std::cin >> value) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return value;
    }
    std::cout << "Ошибка: введите число.\n";
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }
}
