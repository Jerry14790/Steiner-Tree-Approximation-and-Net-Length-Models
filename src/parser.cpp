#include <iosfwd>
#include <vector>
#include <sstream>
#include "parser.h"

namespace Parser {

std::vector<Terminal> parse_instance(std::istream& input)
{
  std::vector<Terminal> terminals;

  do {
    input >> std::ws;
    
    std::string line_buffer;
    std::getline(input, line_buffer);
    std::istringstream line_stream(line_buffer);

    Coordinate x = 0;
    Coordinate y = 0;
    line_stream >> x >> y >> std::ws;
    terminals.emplace_back(Terminal{ x, y });
    if (not line_stream.eof()) {
      throw std::runtime_error("Malformed input: Data line contains more than 2 numbers.");
    } else {
      input >> std::ws;
    }

  } while (input.good() and not input.eof());

  return terminals;
}
} // namespace Parser
