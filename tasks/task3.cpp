#include "task3.h"
#include "file_utils.h"

#include <cstring>
#include <fstream>
#include <iostream>

void Task3::Run(const std::string& in, const std::string& out) {
  std::ifstream fin(in, std::ios::binary);
  if (!fin.is_open()) {
    std::cerr << "Ошибка: не удалось открыть " << in << "\n";
    return;
  }

  std::ofstream fout(out);
  fout << "Куклы для детей 6 лет:\n";
  
  double total = 0;
  int count = 0;
  Toy toy;

  while (fin.read(reinterpret_cast<char*>(&toy), sizeof(Toy))) {
    if (strcmp(toy.name, "Кукла") == 0 && toy.min_age <= 6 && toy.max_age >= 6) {
      fout << "  " << toy.name << " - " << toy.price << " руб. ("
           << toy.min_age << "-" << toy.max_age << " лет)\n";
      total += toy.price;
      ++count;
    }
  }
  fin.close();

  if (count > 0) {
    fout << "Итого кукол: " << count << ", общая стоимость: " << total << " руб.\n";
    fout.close();
    
    std::cout << "Задание 3: найдено кукол = " << count 
              << ", общая стоимость = " << total << " руб.\n";
    std::cout << "Результат сохранён в " << out << "\n";
  } else {
    fout << "Кукол для детей 6 лет не найдено.\n";
    fout.close();
    
    std::cout << "Задание 3: кукол для детей 6 лет не найдено.\n";
    std::cout << "В файл " << out << " записано сообщение об этом.\n";
  }
}