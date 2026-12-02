#include "task6.h"

#include <fstream>
#include <iostream>
#include <string>

void Task6::Run(const std::string& in, const std::string& out, const std::string& letter) {
  std::ifstream fin(in);
  if (!fin.is_open()) {
    std::cerr << "Ошибка: не удалось открыть " << in << "\n";
    return;
  }

  std::ofstream fout(out);
  std::string line;
  int count = 0;

  std::cout << "Задание 6: найденные строки:\n";
  while (std::getline(fin, line)) {
    if (!line.empty()) {
      char line_char = line[0];
      char search_char = letter[0];

      if (line_char >= 'А' && line_char <= 'Я') line_char += 32;
      if (line_char >= 'A' && line_char <= 'Z') line_char += 32;
      
      if (search_char >= 'А' && search_char <= 'Я') search_char += 32;
      if (search_char >= 'A' && search_char <= 'Z') search_char += 32;

      if (line_char == search_char) {
        fout << line << "\n";
        std::cout << "  " << line << "\n";
        ++count;
      }
    }
  }
  fin.close();
  fout.close();

  std::cout << "Строк с '" << letter << "': " << count << " (записано в " << out << ")\n";
}