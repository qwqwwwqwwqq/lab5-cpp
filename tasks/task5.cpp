#include "task5.h"

#include <fstream>
#include <iostream>

void Task5::Run(const std::string& in, const std::string& out) {
  std::ifstream fin(in);
  if (!fin.is_open()) {
    std::cerr << "Ошибка: не удалось открыть " << in << "\n";
    return;
  }

  int first = 0, max_val = 0, value;
  bool is_first = true;
  while (fin >> value) {
    if (is_first) { 
      first = value; 
      max_val = value; 
      is_first = false; 
    }
    else if (value > max_val) {
      max_val = value;
    }
  }
  fin.close();

  int diff = first - max_val;
  
  std::ofstream fout(out);
  fout << "Первый: " << first << "\nМаксимальный: " << max_val << "\nРазность: " << diff << "\n";
  fout.close();

  std::cout << "Задание 5: первый = " << first << ", максимальный = " << max_val 
            << ", разность = " << diff << " (записано в " << out << ")\n";
}