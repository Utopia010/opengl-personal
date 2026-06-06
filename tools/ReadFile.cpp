#include "tools.h"
#include <cassert>
#include <exception>
#include <fstream>
#include <string>
namespace my {
bool readFile(std::string path, std::string &res) {
  std::ifstream file(path);
  if (!file.is_open()) {

    return false;
  }
  std::string line;
  while (std::getline(file, line)) {
    if (auto result = line.find('/');
        result != std::string::npos && result < line.size() - 1 && line[result + 1] == '/')
      line = line.substr(0, result);
    if (line.empty() || line.find_first_not_of(" \t\n\r") == std::string::npos)
      continue;
    res += line + '\n';
  }
  return true;
}

}; // namespace my