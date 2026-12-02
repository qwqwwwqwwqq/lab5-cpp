#ifndef LAB5_FILE_UTILS_H_
#define LAB5_FILE_UTILS_H_

#include <string>

struct Toy {
  char name[50];
  double price;
  int min_age;
  int max_age;
};

class FileUtils {
 public:
  static void FillBinaryInt(const std::string& filename, int count, int min_val, int max_val);
  static void FillBinaryStruct(const std::string& filename, int count, int min_age, int max_age);
  static void FillTextOnePerLine(const std::string& filename, int count, int min_val, int max_val);
  static void FillTextManyPerLine(const std::string& filename, int count, int min_val, int max_val);
  static void FillTextLines(const std::string& filename, int count);
};

#endif