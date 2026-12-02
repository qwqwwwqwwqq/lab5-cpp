#include "task1.h"

#include <fstream>
#include <iostream>

void Task1::Run(const std::string& in, const std::string& out) {
  std::ifstream fin(in, std::ios::binary);
  if (!fin.is_open()) { return; }

  int first = 0, max_val = 0, value;
  bool is_first = true;
  while (fin.read(reinterpret_cast<char*>(&value), sizeof(int))) {
    if (is_first) { first = value; max_val = value; is_first = false; }
    else if (value > max_val) max_val = value;
  }
  fin.close();

  int diff = first - max_val;

  std::ofstream fout(out, std::ios::binary);
  fout.write(reinterpret_cast<const char*>(&first), sizeof(int));
  fout.write(reinterpret_cast<const char*>(&max_val), sizeof(int));
  fout.write(reinterpret_cast<const char*>(&diff), sizeof(int));
  fout.close();

  std::cout << "«адание 1: первый = " << first << ", максимальный = " << max_val 
            << ", разность = " << diff << " (записано в " << out << ")\n";
}