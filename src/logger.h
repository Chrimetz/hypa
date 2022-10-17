//
// Created by torben on 14.10.22.
//

#ifndef PTX_ANALYSER_SRC_LOGGER_H_
#define PTX_ANALYSER_SRC_LOGGER_H_

#include <fstream>

class Logger {
  inline static std::ofstream log_file_;
  inline static std::ofstream error_file_;
 public:
  static void OpenFile();
  static void CloseFile();
  static void Log(std::string msg, std::string level);
};

#endif //PTX_ANALYSER_SRC_LOGGER_H_

