#include <iostream>
#include <string>
#include <fstream>
#include <cstring>
#include <filesystem>

#include "ptx_structures/ptx_program.h"
#include "parser_tools.h"

const char *TypeToString(const Type &t) {
  switch (t) {
    case 0: return "s8";
    case 1: return "s16";
    case 2: return "s32";
    case 3: return "s64";
    case 4: return "u8";
    case 5: return "u16";
    case 6: return "u32";
    case 7: return "u64";
    case 8: return "f16";
    case 9: return "f16x2";
    case 10: return "f32";
    case 11: return "f64";
    case 12: return "b8";
    case 13: return "b16";
    case 14: return "b32";
    case 15: return "b64";
    case 16: return "pred";
    case 17: return "no type";
  }
  return "";
}

const char *StateToString(const RegisterState &rs) {
  switch (rs) {
    case 0: return "reg";
    case 1: return "sreg";
    case 2: return "const";
    case 3: return "global";
    case 4: return "local";
    case 5: return "kernel";
    case 6: return "shared";
    case 7: return "tex";
  }
  return "";
}

void write_to_terminal(const std::string &filename, PtxProgram &pp, bool dynamic, bool one_thread) {
  //std::cout << std::endl;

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
  std::cout << std::endl;

  std::cout << "Total Uses of Registers with type \"reg\": " << pp.GetNumberRegisters(kRegister) << std::endl;
  std::cout << std::endl;

  std::cout << "Number of Instructions to simulate: " << pp.GetNumberOfInstructionsToExecute() << " -> " << (((float) pp.GetNumberOfInstructionsToExecute())/((float) pp.instructions_))*100 << "%" << std::endl;

  if (dynamic) {
    unsigned int i = 0;
    unsigned int count = 0;
    for (auto p=pp.parts_.begin(); p!=pp.parts_.end(); ++p, ++i) {
      std::cerr << "\033[33mStarting " << filename << " Part: " << i << "\033[0m\n";
      count += p->Execute(one_thread);
    }
    std::cout << "Dynamic Instruction Count: " << count << "\n";
  }

#ifdef VERBOSE
  /*for (const PtxPart &p: pp.parts_) {
    std::cout << "New Part\n";
    for (const auto &[key, value] : p.regState_) {
      std::cout << "Reg: " << key << " Type: " << TypeToString(p.regType_.at(key)) << " State: " << StateToString(value) << " Uses: " << p.regUses_.at(key) << std::endl;
    }
    for (const auto &[key, value] : p.blocks_) {
      std::cout << "New Block: " << key << std::endl;
      //for (const PtxInstruction &i : value) {
        // std::cout << i.name_ << " - ";
      //}
      std::cout << std::endl;
    }
  }*/
#endif
}

//"\"Filename\";\"Ptx Version\";\"Ptx Target\";\"Ptx Adress Size\";\"File Instructions\";\"CTAs\";\"Thread Count\";\"Static Instructions\";\"Dynamic Instruction Count\"\n";
void write_to_csv(const std::string &filename, PtxProgram &pp, bool dynamic, bool one_thread) {
  std::string output = "\"" + filename + "\";";
  output += "\"" + pp.version_ + "\";";
  output += "\"" + pp.target_ + "\";";
  output += "\"" + pp.address_size_ + "\";";
  output += "\"" + std::to_string(pp.instructions_) + "\";";
  output += "\"" + std::to_string(pp.GetCTACount()) + "\";";
  output += "\"" + std::to_string(pp.threads_) + "\";";
  output += "\"" + std::to_string(pp.GetInstructionsAllThreads()) + "\"";

  if (dynamic) {
#if VERBOSE
	auto start = std::chrono::high_resolution_clock::now();
#endif
	unsigned int i = 0;
	unsigned int count = 0;
	for (auto p=pp.parts_.begin(); p!=pp.parts_.end(); ++p, ++i) {
	  std::cerr << "\033[33mStarting " << filename << " Part: " << i << "\033[0m\n";
	  count += p->Execute(one_thread);
	}
	output += ";\"" + std::to_string(count) + "\"";
#if VERBOSE
	auto end = std::chrono::high_resolution_clock::now();
	auto duration = duration_cast<std::chrono::microseconds>(end-start);
	output += ";\"" + std::to_string(duration.count()) + "\"";
#endif
  }

  output += "\n";

  std::cout << output;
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

void HandleFilename(const std::string &filename, bool dynamic, bool one_thread, bool csv) {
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

  if (csv) {
	write_to_csv(filename, pp, dynamic, one_thread);
  } else {
	write_to_terminal(filename, pp, dynamic, one_thread);
  }

  std::string graph_path("graphs/");

  size_t pos = filename.find_last_of('/');
  if (pos == std::string::npos) {
    graph_path += filename;
  } else {
    graph_path += filename.substr(pos + 1);
  }

  pp.ExportGraphs(graph_path);
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cout << "Usage: " << argv[0] << " [files]..." << std::endl;
  } else {
    bool dynamic = true;
    bool one_thread = false;
	bool csv = false;

    for (int i=1; i<argc; i++) {
      if (std::strcmp("-s", argv[i]) == 0) {
        dynamic = false;
      } else if (std::strcmp("-oT", argv[i]) == 0) {
        one_thread = true;
	  } else if (std::strcmp("-csv", argv[i]) == 0) {
		csv = true;
	  }
    }

	// CSV Header
	if (csv) {
	  if (dynamic) {
#if VERBOSE
		std::cout << "\"Filename\";\"Ptx Version\";\"Ptx Target\";\"Ptx Adress Size\";\"File Instructions\";\"CTAs\";\"Thread Count\";\"Static Instructions\";\"Dynamic Instruction Count\";\"Duration (msec)\"\n";
#else
		std::cout << "\"Filename\";\"Ptx Version\";\"Ptx Target\";\"Ptx Adress Size\";\"File Instructions\";\"CTAs\";\"Thread Count\";\"Static Instructions\";\"Dynamic Instruction Count\"\n";
#endif
	  } else {
		std::cout << "\"Filename\";\"Ptx Version\";\"Ptx Target\";\"Ptx Adress Size\";\"File Instructions\";\"CTAs\";\"Thread Count\";\"Static Instructions\";\n";
	  }
	}

    for (int i = 1; i < argc; i++) {
      if (std::strcmp("-s", argv[i]) != 0 && std::strcmp("-oT", argv[i]) != 0 && std::strcmp("-csv", argv[i]) != 0) {
		if (std::filesystem::is_directory(argv[i])) {
		  for (const auto &file : std::filesystem::recursive_directory_iterator(argv[i])) {
			if (file.path().extension() == ".ptx") {
			  HandleFilename(file.path(), dynamic, one_thread, csv);
			}
		  }
		} else {
		  HandleFilename(argv[i], dynamic, one_thread, csv);
		}
      }
    }
  }
  return 0;
}

