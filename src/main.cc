#include <iostream>
#include <string>
#include <cstring>
#include <filesystem>

#include "ptx_structures/ptx_program.h"
#include "parser_tools.h"
#include "data_structures/options.h"
#include "logger.h"

void write_to_terminal(const std::string &filename, PtxProgram &pp) {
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

  std::cout << "Number of Instructions to simulate: " << pp.GetNumberOfInstructionsToExecute() << " -> "
            << (((float) pp.GetNumberOfInstructionsToExecute()) / ((float) pp.instructions_)) * 100 << "%" << std::endl;

  if (!Options::static_mode) {
    unsigned int i = 0;
    unsigned int count = 0;
    for (auto p = pp.parts_.begin(); p != pp.parts_.end(); ++p, ++i) {
      if (Options::verbose) {
        Logger::Log("main.cc:write_to_terminal | Starting " + filename + " Part: " + std::to_string(i) + "\n", "DEBUG");
      }
      count += p->Execute();
    }
    std::cout << "Dynamic Instruction Count: " << count << "\n";
  }
}

void write_to_csv(const std::string &filename, PtxProgram &pp) {
  std::string output = "\"" + filename + "\";";
  output += "\"" + pp.version_ + "\";";
  output += "\"" + pp.target_ + "\";";
  output += "\"" + pp.address_size_ + "\";";
  output += "\"" + std::to_string(pp.instructions_) + "\";";
  output += "\"" + std::to_string(pp.GetCTACount()) + "\";";
  output += "\"" + std::to_string(pp.threads_) + "\";";
  output += "\"" + std::to_string(pp.GetInstructionsAllThreads()) + "\"";

  if (!Options::static_mode) {
    auto start = std::chrono::high_resolution_clock::now();
    unsigned int i = 0;
    unsigned int count = 0;
    for (auto p = pp.parts_.begin(); p != pp.parts_.end(); ++p, ++i) {
      if (Options::verbose) {
        Logger::Log("main.cc:write_to_csv | Starting " + filename + " Part: " + std::to_string(i) + "\n", "DEBUG");
      }
      count += p->Execute();
    }
    //count += pp.parts_[98].Execute();
    output += ";\"" + std::to_string(count) + "\"";

    if (Options::verbose) {
      auto end = std::chrono::high_resolution_clock::now();
      auto duration = duration_cast<std::chrono::microseconds>(end - start);
      output += ";\"" + std::to_string(duration.count()) + "\"";
    }
  }

  output += "\n";

  std::cout << output;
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

  if (Options::csv) {
    write_to_csv(filename, pp);
  } else {
    write_to_terminal(filename, pp);
  }

  if (Options::graphs) {
    std::string graph_path("graphs/");

    size_t pos = filename.find_last_of('/');
    if (pos == std::string::npos) {
      graph_path += filename;
    } else {
      graph_path += filename.substr(pos + 1);
    }

    pp.ExportGraphs(graph_path);
  }
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cout << "Usage: " << argv[0] << " [files]..." << std::endl;
  } else {
    Options::static_mode = false;
    Options::one_thread = false;
    Options::csv = false;
    Options::verbose = false;
    Options::graphs = false;

    std::map<std::string, bool *> cli_ops;
    cli_ops["-s"] = &Options::static_mode;
    cli_ops["-ot"] = &Options::one_thread;
    cli_ops["-csv"] = &Options::csv;
    cli_ops["-g"] = &Options::graphs;
    cli_ops["-v"] = &Options::verbose;

    for (int i = 1; i < argc; i++) {
      if (cli_ops.find(argv[i]) != cli_ops.end()) {
        (*cli_ops[argv[i]]) = true;
      }
    }

    if (Options::verbose) {
      Logger::OpenFile();
    }

    // CSV Header
    if (Options::csv) {
      if (!Options::static_mode) {
        if (Options::verbose) {
          std::cout
              << "\"Filename\";\"Ptx Version\";\"Ptx Target\";\"Ptx Adress Size\";\"File Instructions\";\"CTAs\";\"Thread Count\";\"Static Instructions\";\"Dynamic Instruction Count\";\"Duration (msec)\"\n";
        } else {
          std::cout
              << "\"Filename\";\"Ptx Version\";\"Ptx Target\";\"Ptx Adress Size\";\"File Instructions\";\"CTAs\";\"Thread Count\";\"Static Instructions\";\"Dynamic Instruction Count\"\n";
        }
      } else {
        std::cout
            << "\"Filename\";\"Ptx Version\";\"Ptx Target\";\"Ptx Adress Size\";\"File Instructions\";\"CTAs\";\"Thread Count\";\"Static Instructions\";\n";
      }
    }

    for (int i = 1; i < argc; i++) {
      if (cli_ops.find(argv[i]) == cli_ops.end()) {
        if (std::filesystem::is_directory(argv[i])) {
          for (const auto &file : std::filesystem::recursive_directory_iterator(argv[i])) {
            if (file.path().extension() == ".ptx" && !std::filesystem::is_directory(file)) {
              HandleFilename(file.path());
            }
          }
        } else {
          HandleFilename(argv[i]);
        }
      }
    }

    if (Options::verbose) {
      Logger::CloseFile();
    }
  }
  return 0;
}

