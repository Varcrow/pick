#include <clargs/clargs.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <tuple>
#include <vector>

#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_YELLOW "\x1b[33m"
#define ANSI_COLOR_BLUE "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN "\x1b[36m"
#define ANSI_COLOR_RESET "\x1b[0m"

void PickError(const std::string &msg) {
  std::cerr << "pick: " << msg << std::endl;
}

int main(int argc, char *argv[]) {
  Clargs clargs;
  std::string query;
  std::string file;
  std::vector<std::tuple<int, std::string>> matchedLines;

  // Add options to clargs
  clargs.AddOption("query", "-q", "--query", true, OptionType::PARAM)
      .AddOption("path", "-p", "--path", true, OptionType::PARAM);

  // Attempt to parse options and see if any errors occured; return if so
  if (!clargs.Parse(argc, argv)) {
    for (const auto &error : clargs.GetErrors()) {
      switch (error.type) {
      case ParseErrorType::UnknownArgument:
        PickError("unexpected option " + error.flag);
        break;
      case ParseErrorType::DuplicateArgument:
        PickError("duplicate option " + error.flag);
        break;
      case ParseErrorType::MissingRequired:
        PickError("expected option " + error.flag);
        break;
      case ParseErrorType::MissingValue:
        PickError("expected value for option " + error.flag);
        break;
      }
    }
    return 1;
  }

  // Get required params from clargs
  query = clargs.GetOption("query")->param;
  file = clargs.GetOption("path")->param;

  // Little message
  std::cout << "Searching for " << "\"" << query << "\"" << " in file " << "\""
            << file << "\"" << std::endl;

  // Check if file exists; return if not
  if (!std::filesystem::exists(file)) {
    PickError("file " + file + " does not exist.");
    return 1;
  }

  // Open the file
  std::ifstream ifile(file);
  if (!ifile.is_open()) {
    PickError("failed to open file " + file);
    return 1;
  }

  // Read lines checking for matches
  int lineNum = 1;
  std::string line, word;
  while (std::getline(ifile, line)) {
    std::stringstream ss(line);

    while (ss >> word) {
      if (word == query) {
        matchedLines.push_back({lineNum, line});
      }
    }

    lineNum++;
  }
  ifile.close();

  // Print results
  for (auto& [number, line] : matchedLines) {
    std::cout << "line " << number << ": " << line << std::endl;  
  }

  return 0;
}
