#include <iostream>
#include <fstream>

#include "ptx_program.h"
#include "parser_tools.h"

void write_to_terminal(const std::string &filename, PtxProgram &pp) {
  std::cout << std::endl;

  /*for (const PtxPart& p : pp.parts_) {
    std::cout << "New Part" << std::endl;
    for (const PtxInstruction& i : p.instructions_) {
      std::cout << i.name_ << std::endl;
    }
    std::cout << std::endl;
  }
  std::cout << std::endl;*/

  std::cout << "Filename: " << filename << std::endl;
  std::cout << "PTX Version: " << pp.version_ << std::endl;
  std::cout << "PTX Target: " << pp.target_ << std::endl;
  std::cout << "PTX Address Size: " << pp.address_size_ << std::endl;
  std::cout << std::endl;

  std::cout << "Instructions written in PTX File: " << pp.instructions_ << std::endl;
  std::cout << "Weighted Instructions written in PTX File: " << pp.weighted_instructions_ << std::endl;
  std::cout << std::endl;

  std::cout << "CTAs: " << pp.GetCTACount() << std::endl;
  std::cout << "Thread Count: " << pp.threads_ << std::endl;
  std::cout << "Total Number of Floating Point Instructions: " << pp.GetTotalFPI() << std::endl;
  std::cout << "Total Number of Instructions: " << pp.GetInstructionsAllThreads() << std::endl;

  #ifdef VERBOSE
  for (const PtxPart &p: pp.parts_) {
    std::cout << "New Part\n";
    for (const auto &[key, value] : p.blocks_) {
      std::cout << "New Block: " << key << std::endl;
      for (const PtxInstruction &i : value) {
        std::cout << i.name_ << " - ";
      }
      std::cout << std::endl;
    }
  }
  #endif
}

void write_to_tex(const std::string &filename, PtxProgram &pp) {
  std::ofstream tex_file("analyse.tex");

  tex_file << "\\documentclass{article}\n\n";
  tex_file << "\\begin{document}\n";
  tex_file << "\\begin{center}\n";
  tex_file << "\\begin{tabular}{l|l}\n";

  tex_file << "Filename&\\verb|" << filename << "|\\\\\n";
  tex_file << "PTX Version&" << pp.version_ << "\\\\\n";
  tex_file << "PTX Target&\\verb|" << pp.target_ << "|\\\\\n";
  tex_file << "PTX Address Size&" << pp.address_size_ << "\\\\\n";
  tex_file << "Instructions written in PTX File&" << pp.instructions_ << "\\\\\n";
  tex_file << "Weighted Instructions written in PTX File&" << pp.weighted_instructions_ << "\\\\\n";
  tex_file << "CTAs&" << pp.GetCTACount() << "\\\\\n";
  tex_file << "Thread Count&" << pp.threads_ << "\\\\\n";
  tex_file << "Instructions in all Threads&" << pp.GetInstructionsAllThreads() << "\\\\\n";

  tex_file << "\\end{tabular}\n";
  tex_file << "\\end{center}\n";
  tex_file << "\\end{document}\n";

  tex_file.close();

  system("pdflatex analyse.tex");
}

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

  ptx_file.close();

  write_to_terminal(filename, pp);

}

int main(int argc, char *argv[]) {
  if (argc < 2) {
	std::cout << "Usage: " << argv[0] << " [files]..." << std::endl;
  } else {
	for (int i=1; i<argc; i++) {
	  HandleFilename(argv[i]);
	}
  }
  return 0;
}

