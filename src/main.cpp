#include <fstream>
#include <iostream>
#include <span>
#include "parser.h"
#include "bbcsmodels.h"
#include "treemodels.h"
#include "common.h"

void print_usage(std::span<char const*> args)
{
  std::cout << "Calculates different netlength models on the given instance :" << std::endl
            << "Bounding box, Clique, Star, MST and a Steiner tree approximation." << std::endl
            << "Usage: " << args[0] << " file" << std::endl;
}

int main(int argc, char const* argv[])
{
  auto const args = std::span(argv, argc);
  if (argc != 2) {
    print_usage(args);
    return 1;
  }
  try {
    std::ifstream input_file(args[1]);
    if (input_file.bad() or input_file.fail()) {
      throw std::runtime_error("Cannot open file: " + std::string(args[1]));
    }
    auto const terminals = Parser::parse_instance(input_file);

    std::cout << bounding_box(terminals) << std::endl;

    // std::fixed print the netlength as "full number" instead of scientific notation
    std::cout << std::fixed << clique(terminals) << std::endl;

    std::cout << star(terminals) << std::endl;

    std::cout << spanning_tree(terminals) << std::endl;

    std::cout << steiner_tree(terminals) << std::endl;

  } catch (std::exception const& e) {
    std::cout << "Exception occurred: " << e.what() << std::endl;
    return 1;
  }

  return EXIT_SUCCESS;
}
