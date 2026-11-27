#include <iostream>
#include <sstream>
#include <vector>

/*
  Usage: pick [query] [file_path] [mode(lines or highlight)] [color]
*/

#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_YELLOW "\x1b[33m"
#define ANSI_COLOR_BLUE "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN "\x1b[36m"
#define ANSI_COLOR_RESET "\x1b[0m"

int main(int argc, char *argv[]) {
  std::string query{""};
  std::string file_path{""};
  std::string mode{""};
  std::string color{""};
  std::string args{""};
  std::vector<std::string> lines{};

  try {
    // Check minimum arg count
    if (argc < 3) {
      throw "Not enough args.";
    }

    // Collect args with space between
    for (int i = 1; i < argc; i++) {
      args.append(argv[i]);
      if (i < argc - 1)
        args.append(" ");
    }

    // Extract any args into strings
    std::stringstream iss{args};
    iss >> query >> file_path >> mode >> color;

  } catch (const char *msg) {
    std::cout << "Error: " << msg << std::endl;
    return -1;
  }

  return 0;
}
