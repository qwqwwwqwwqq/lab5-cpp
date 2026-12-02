#include "task4.h"

#include <fstream>
#include <iostream>

void Task4::Run(const std::string& in, const std::string& out) {
  std::ifstream fin(in);
  std::ofstream fout(out);
  int value;
  
  std::cout << "Задание 4: новый файл " << out << ":\n";
  while (fin >> value) {
    fout << value - 1 << "\n";
    std::cout << "  " << value - 1 << "\n";
  }
  fin.close(); fout.close();
  std::cout << "(записано в " << out << ")\n";
}