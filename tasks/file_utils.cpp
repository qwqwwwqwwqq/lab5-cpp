#include "file_utils.h"

#include <cstring>
#include <fstream>
#include <iostream>
#include <cstdlib>

void FileUtils::FillBinaryInt(const std::string& filename, int count, int min_val, int max_val) {
  std::ofstream file(filename, std::ios::binary);
  if (!file.is_open()) {
    std::cerr << "Ошибка: не удалось открыть файл " << filename << "\n";
    return;
  }
  for (int i = 0; i < count; ++i) {
    int value = min_val + rand() % (max_val - min_val + 1);
    file.write(reinterpret_cast<const char*>(&value), sizeof(int));
  }
  file.close();
  std::cout << "Файл " << filename << " заполнен " << count << " числами.\n";
}

void FileUtils::FillBinaryStruct(const std::string& filename, int count, int min_age, int max_age) {
  std::ofstream file(filename, std::ios::binary);
  if (!file.is_open()) {
    std::cerr << "Ошибка: не удалось открыть файл " << filename << "\n";
    return;
  }
  const char* names[] = {"Кукла", "Мяч", "Конструктор", "Кубики", "Машинка", "Пазл", "Робот"};
  int names_count = 7;
  for (int i = 0; i < count; ++i) {
    Toy toy;
    strncpy(toy.name, names[rand() % names_count], 50);
    toy.name[49] = '\0';
    toy.price = 100 + rand() % 4901;  // 100 - 5000
    
    toy.min_age = min_age + rand() % (max_age - min_age + 1);
    
    if (toy.min_age < max_age) {
      toy.max_age = toy.min_age + 1 + rand() % (max_age - toy.min_age);
    } else {
      toy.max_age = toy.min_age; 
    }
    file.write(reinterpret_cast<const char*>(&toy), sizeof(Toy));
  }
  file.close();
  std::cout << "Файл " << filename << " заполнен " << count << " игрушками.\n";
}

void FileUtils::FillTextOnePerLine(const std::string& filename, int count, int min_val, int max_val) {
  std::ofstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Ошибка: не удалось открыть файл " << filename << "\n";
    return;
  }
  for (int i = 0; i < count; ++i) {
    file << min_val + rand() % (max_val - min_val + 1) << "\n";
  }
  file.close();
  std::cout << "Файл " << filename << " заполнен (по одному числу в строке).\n";
}

void FileUtils::FillTextManyPerLine(const std::string& filename, int count, int min_val, int max_val) {
  std::ofstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Ошибка: не удалось открыть файл " << filename << "\n";
    return;
  }
  int written = 0;
  while (written < count) {
    int per_line = 1 + rand() % 5;
    for (int i = 0; i < per_line && written < count; ++i) {
      file << min_val + rand() % (max_val - min_val + 1);
      if (i < per_line - 1 && written < count - 1) file << " ";
      ++written;
    }
    file << "\n";
  }
  file.close();
  std::cout << "Файл " << filename << " заполнен (по несколько чисел в строке).\n";
}

void FileUtils::FillTextLines(const std::string& filename, int count) {
  std::ofstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Ошибка: не удалось открыть файл " << filename << "\n";
    return;
  }
  
  const char* words[] = {
    "Привет", "Мир", "Лабораторная", "Файл", "Данные", 
    "Строка", "Текст", "Кот", "Собака", "Дом",
    "Ёлка", "Юла", "Щука", "Яблоко", "Чайник",
    "Шар", "Цирк", "Хлеб", "Утка", "Эхо",
    "Арбуз", "Береза", "Волга", "Гриб", "Зима",
    "Игра", "Йогурт", "Книга", "Лампа", "Море",
    "Нос", "Окно", "Парк", "Река", "Сок",
    "Туча", "Утро", "Флаг", "Цветок", "Часы"
  };
  int words_count = 40;
  
  for (int i = 0; i < count; ++i) {
    int word_count = 1 + rand() % 5;
    for (int j = 0; j < word_count; ++j) {
      file << words[rand() % words_count];
      if (j < word_count - 1) file << " ";
    }
    file << "\n";
  }
  file.close();
  std::cout << "Файл " << filename << " заполнен " << count << " строками.\n";
}