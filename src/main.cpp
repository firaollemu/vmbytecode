#include "cli.hpp"

#include "bytecode/parser.hpp"
#include "bytecode/prettyprinter.hpp"

#include <iostream>

static std::string read_istream(std::istream &is) {
  return std::string(std::istreambuf_iterator<char>(is),
                     std::istreambuf_iterator<char>());
}

int main(int argc, char **argv) {
  Command command = cli_parse(argc, argv);

  std::string contents = read_istream(*command.input_stream);
  std::string input_filename = command.input_filename;
  std::string output_filename = command.output_filename;

  // TODO: Remove this debug print
  std::cout << "Input filename: " << input_filename << "\n"
            << "Input file contents: " << contents << "\n"
            << "Output filename: " << output_filename << "\n";

  switch (command.kind) {
  case CommandKind::SCAN:
    std::cerr << "Error: Scan command not yet implemented" << std::endl;
    break;
  case CommandKind::PARSE:
    std::cerr << "Error: Parse command not yet implemented" << std::endl;
    break;
  case CommandKind::COMPILE:
    std::cerr << "Error: Compile command not yet implemented" << std::endl;
    break;
  case CommandKind::INTERPRET:
    std::cerr << "Error: Interpret command not yet implemented" << std::endl;
    break;
  case CommandKind::VM: {
    auto bytecode = bytecode::parse(contents);
    bytecode::prettyprint(bytecode, *command.output_stream);
    break;
  }
  }

  return 0;
}