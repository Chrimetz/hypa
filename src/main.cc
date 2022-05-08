#include <iostream>
#include <fstream>
#include <list>

#include "ptx_program.h"
#include "parser_tools.h"

int main() {
  std::ifstream ptx_file("../resources/module_0000.ptx");

  PtxProgram pp;

  if (ptx_file.is_open()) {
    std::string line;
    while (ptx_file) {
      std::getline(ptx_file, line);
      Trim(line);
      if (!line.empty() && !IsComment(line)) {
        HandleLine(line, pp);
      }
    }
  }

  std::cout << "PTX Version: " << pp.version_ << std::endl;
  std::cout << "PTX Target: " << pp.target_ << std::endl;
  std::cout << "PTX Address Size: " << pp.address_size_ << std::endl;
  std::cout << "Instructions: " << pp.instructions_ << std::endl;
  std::cout << "Weighted Instructions: " << pp.weighted_instructions_ << std::endl;

  return 0;
}

