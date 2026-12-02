#include <clocale>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>

#include "tasks/file_utils.h"
#include "tasks/input_utils.h"
#include "tasks/task1.h"
#include "tasks/task2.h"
#include "tasks/task3.h"
#include "tasks/task4.h"
#include "tasks/task5.h"
#include "tasks/task6.h"

void PrintBinaryIntFile(const std::string& filename) {
  std::ifstream fin(filename, std::ios::binary);
  if (!fin.is_open()) {
    std::cout << "  [Файл " << filename << " не найден]\n";
    return;
  }
  std::cout << "  Содержимое " << filename << ": ";
  int value;
  while (fin.read(reinterpret_cast<char*>(&value), sizeof(int))) {
    std::cout << value << " ";
  }
  std::cout << "\n";
  fin.close();
}

void PrintBinaryStructFile(const std::string& filename) {
  std::ifstream fin(filename, std::ios::binary);
  if (!fin.is_open()) {
    std::cout << "  [Файл " << filename << " не найден]\n";
    return;
  }
  std::cout << "  Содержимое " << filename << ":\n";
  Toy toy;
  while (fin.read(reinterpret_cast<char*>(&toy), sizeof(Toy))) {
    std::cout << "    " << toy.name << ", цена: " << toy.price 
              << " руб., возраст: " << toy.min_age << "-" << toy.max_age << " лет\n";
  }
  fin.close();
}

void PrintTextFile(const std::string& filename) {
  std::ifstream fin(filename);
  if (!fin.is_open()) {
    std::cout << "  [Файл " << filename << " не найден]\n";
    return;
  }
  std::cout << "  Содержимое " << filename << ":\n";
  std::string line;
  while (std::getline(fin, line)) {
    std::cout << "    " << line << "\n";
  }
  fin.close();
}

int main() {
  system("chcp 1251 > nul");
  setlocale(LC_ALL, "Russian");
  srand(static_cast<unsigned int>(time(nullptr)));

  std::cout << "Задание 1. Найти разность первого и максимального элементов\n";
  std::cout << "Введите параметры для генерации исходных данных:\n";
  int c1 = ReadIntInRange("  Сколько чисел в файле? (1-100): ", 1, 100);
  int mn1 = ReadInt("  Минимальное значение (может быть отрицательным): ");
  int mx1 = ReadInt("  Максимальное значение (может быть отрицательным): ");
  if (mn1 > mx1) { int t = mn1; mn1 = mx1; mx1 = t; }
  
  FileUtils::FillBinaryInt("task1_input.bin", c1, mn1, mx1);
  PrintBinaryIntFile("task1_input.bin"); 
  Task1::Run("task1_input.bin", "task1_output.bin");
  std::cout << "\n";

  std::cout << "Задание 2. Заполнение матрицы числами из файла + замена кратных\n";
  std::cout << "Введите параметры для генерации матрицы:\n";
  int n = ReadIntInRange("  Размер матрицы n (1-20, отрицательным быть не может): ", 1, 20);
  int mn2 = ReadInt("  Минимальное значение элемента (может быть отрицательным): ");
  int mx2 = ReadInt("  Максимальное значение: ");
  if (mn2 > mx2) { int t = mn2; mn2 = mx2; mx2 = t; }
  
  FileUtils::FillBinaryInt("task2_input.bin", n * n, mn2, mx2);
  PrintBinaryIntFile("task2_input.bin");
  Task2::Run("task2_input.bin", "task2_output.bin", n);
  std::cout << "\n";

  std::cout << "Задание 3. Стоимость кукол для 6 лет\n";
  int c3 = ReadIntInRange("Сколько игрушек сгенерировать? (1-100): ", 1, 100);
  int min_age = ReadIntInRange("Минимальный возраст (0-100): ", 0, 100);
  int max_age = ReadIntInRange("Максимальный возраст (0-100): ", min_age, 100);
  
  FileUtils::FillBinaryStruct("task3_input.bin", c3, min_age, max_age);
  PrintBinaryStructFile("task3_input.bin");
  Task3::Run("task3_input.bin", "task3_output.txt");
  PrintTextFile("task3_output.txt");
  std::cout << "\n";

  std::cout << "Задание 4. Уменьшение элементов на 1\n";
  std::cout << "Введите параметры для генерации чисел:\n";
  int c4 = ReadIntInRange("  Сколько чисел в файле? (1-100): ", 1, 100);
  int mn4 = ReadInt("  Минимальное значение (может быть отрицательным): ");
  int mx4 = ReadInt("  Максимальное значение: ");
  if (mn4 > mx4) { int t = mn4; mn4 = mx4; mx4 = t; }
  
  FileUtils::FillTextOnePerLine("task4_input.txt", c4, mn4, mx4);
  PrintTextFile("task4_input.txt");
  Task4::Run("task4_input.txt", "task4_output.txt");
  std::cout << "\n";

  std::cout << "Задание 5. Разность первого и максимального элемента\n";
  std::cout << "Введите параметры для генерации чисел:\n";
  int c5 = ReadIntInRange("  Сколько чисел в файле? (1-100): ", 1, 100);
  int mn5 = ReadInt("  Минимальное значение (может быть отрицательным): ");
  int mx5 = ReadInt("  Максимальное значение: ");
  if (mn5 > mx5) { int t = mn5; mn5 = mx5; mx5 = t; }
  
  FileUtils::FillTextManyPerLine("task5_input.txt", c5, mn5, mx5);
  PrintTextFile("task5_input.txt");
  Task5::Run("task5_input.txt", "task5_output.txt");
  std::cout << "\n";

  std::cout << "Задание 6. Строки с заданной буквы\n";
  int c6 = ReadIntInRange("Сколько строк сгенерировать? (1-50): ", 1, 50);
  
  FileUtils::FillTextLines("task6_input.txt", c6);
  PrintTextFile("task6_input.txt");
  std::string letter;
  std::cout << "С какой буквы должны начинаться строки? ";
  std::cin >> letter;
  
  Task6::Run("task6_input.txt", "task6_output.txt", letter);
  PrintTextFile("task6_output.txt");

  std::cout << "\nВсе задания выполнены.\n";
  return 0;
}