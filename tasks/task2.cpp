#include "task2.h"

#include <fstream>
#include <iostream>
#include <vector>

void Task2::Run(const std::string& in, const std::string& out, int n) {
  std::ifstream fin(in, std::ios::binary);
  if (!fin.is_open()) {
    std::cerr << "Ошибка: не удалось открыть " << in << "\n";
    return;
  }

  std::vector<std::vector<int>> matrix(n, std::vector<int>(n, 0));
  int value, count = 0;
  while (fin.read(reinterpret_cast<char*>(&value), sizeof(int)) && count < n * n) {
    matrix[count / n][count % n] = value;
    ++count;
  }
  fin.close();

  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      int sum = (i + 1) + (j + 1);
      if (matrix[i][j] % sum == 0) {
        matrix[i][j] /= sum;
      }
    }
  }

  std::ofstream fout(out, std::ios::binary);
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      fout.write(reinterpret_cast<const char*>(&matrix[i][j]), sizeof(int));
    }
  }
  fout.close();

  std::cout << "Задание 2: матрица " << n << "x" << n << ":\n";
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      std::cout << matrix[i][j] << "\t";
    }
    std::cout << "\n";
  }
  std::cout << "(записано в " << out << ")\n";
}