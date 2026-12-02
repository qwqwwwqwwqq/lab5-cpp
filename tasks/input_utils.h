#ifndef LAB5_INPUT_UTILS_H_
#define LAB5_INPUT_UTILS_H_

#include <string>

int ReadInt(const std::string& prompt);
int ReadIntInRange(const std::string& prompt, int min_val, int max_val);
double ReadDouble(const std::string& prompt);

#endif