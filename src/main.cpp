#include <iostream>
#include <vector>

/*
  Usage: pick [query] [file_path] [mode(lines or highlight)] [color]
*/

enum Mode { LINES, HIGHLIGHTS };

int main(int argc, char *argv[]) {
  std::string query{""};
  std::string file_path{""};
  std::string args{""};
  std::vector<std::string> lines{};
  Mode mode = LINES;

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

    std::cout << args << std::endl;
  
  } catch (const char *msg) {
    std::cout << "Error: " << msg << std::endl;
    return -1;
  }

  return 0;
}
