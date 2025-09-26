#include "cli.hpp"

#include "mitscript/lexer.hpp"
#include "mitscript/parser.hpp"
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

  switch (command.kind) {
  case CommandKind::SCAN: {
    auto tokens = mitscript::lex(contents);
    for (const auto &token : tokens) {
        if (token.kind == mitscript::TokenKind::EOF_TOKEN) continue;
        std::cout << token.start_line << " ";
        switch (token.kind)
        {
        case mitscript::TokenKind::INTLITERAL:
          std::cout << "INTLITERAL " << token.text << "\n"; break;
        case mitscript::TokenKind::STRINGLITERAL:
          std::cout << "STRINGLITERAL " << token.text << "\n"; break;
        case mitscript::TokenKind::BOOLEANLITERAL:
          std::cout << "BOOLEANLITERAL " << token.text << "\n"; break;
        case mitscript::TokenKind::IDENTIFIER:
          std::cout << "IDENTIFIER " << token.text << "\n"; break;
        default:
          std::cout << token.text << "\n"; break;
        }
    }
    break;
  }
  case CommandKind::PARSE: {
    auto tokens = mitscript::lex(contents);
    mitscript::ParseResult res = mitscript::parse_program(tokens);
    
    if (!res.ok) {
      std::cerr << "Parse error"
                << (res.error.empty() ? "" : ": " + res.error) << "\n";
      return 1;
    }
    
    return 0;
   
  }
  case CommandKind::COMPILE: {
    std::cerr << "Error: Compile command not yet implemented" << std::endl;
    break;
  }
  case CommandKind::INTERPRET: {
    std::cerr << "Error: Interpret command not yet implemented" << std::endl;
    break;
  }
  case CommandKind::VM: {
    // auto bytec = bytecode::parse(contents);
    // bytecode::prettyprint(bytec, *command.output_stream);
    // break;
    std::cerr << "Error: VM not built in this configuration.\n";
    return 1;
  }
  }

  return 0;
}