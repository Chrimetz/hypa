#include <iostream>
#include <fstream>

#include "ptx_program.h"
#include "parser_tools.h"

void HandleFilename(const std::string &filename) {
  std::ifstream ptx_file(filename);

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

  std::cout << std::endl;
  std::cout << "Filename: " << filename << std::endl;
  std::cout << "PTX Version: " << pp.version_ << std::endl;
  std::cout << "PTX Target: " << pp.target_ << std::endl;
  std::cout << "PTX Address Size: " << pp.address_size_ << std::endl;
  std::cout << "Instructions: " << pp.instructions_ << std::endl;
  std::cout << "Weighted Instructions: " << pp.weighted_instructions_ << std::endl;

}

int main(int argc, char *argv[]) {
  if (argc < 2) {
	HandleFilename("../resources/module_0000.ptx");
  } else {
	for (int i=1; i<argc; i++) {
	  HandleFilename(argv[i]);
	}
  }
  return 0;
}

