/**
 * @file options.cpp
 * @brief Command-line parsing and help screen of passgen.
 *
 * Implements the help screen and the function that reads argc/argv, validates
 * each argument and fills the RunningOptions struct.
 *
 * @author Gabriel Henrique Rocha de Carvalho
 */

#include "options.hpp"

#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <string_view>

/**
 * @brief Displays the help screen and an optional message.
 *
 * @param msg Error message displayed before the options; may be empty.
 */
void usage(std::string_view msg = "") {
  if (!msg.empty()) {
    std::cerr << msg << "\n\n";
  } 

  std::cout << "-- Welcome to passgen v 1.0, © UFRN --\n\n"
            << "This program generates passwords of specific length\n"
            << "based on the selection of groups of characters.\n\n"
            << "Usage: passgen [<options>]\n"
            << "  --len n            Size of the password (default is 7).\n"
            << "  -f, --force        Force program to preserve the requested password length,\n"
            << "                     even if the number of groups requested is greater than\n"
            << "                     the password length.\n"
            << "  -l, --lower        Add random characters from [a-z].\n"
            << "  -u, --upper        Add random characters from [A-Z].\n"
            << "  -d, --digits       Add random characters from [0-9].\n"
            << "  -o, --logograms    Add random characters from [#$%&@^`~].\n"
            << "  -p, --punctuation  Add random characters from [.,;:].\n"
            << "  -q, --quotes       Add random characters from [\"'].\n"
            << "  -s, --slashes      Add random characters from [\\/|_-].\n"
            << "  -m, --math         Add random characters from [*+!?=].\n"
            << "  -b, --braces       Add random characters from [{}[]()].\n"
            << "  -a, --all-groups   Add random characters from all the above groups.\n"
            << "  -v, --verbose      Prints extra information besides the password.\n"
            << "  -h, --help         Show this help screen.\n";
}

/**
 * @brief Validates and parses the command-line arguments.
 *
 * Each recognized option updates the corresponding field in @p run_options.
 * Invalid options or values display the help text and terminate the program
 * with an error status.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments.
 * @param run_options Structure updated with the parsed options.
 */
void validate_arguments(int argc, char* argv[], RunningOptions& run_options) {
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "-h") == 0 || std::strcmp(argv[i], "--help") == 0) {
      usage();
      std::exit(EXIT_SUCCESS);
    } else if (std::strcmp(argv[i], "--len") == 0) {
      if (i + 1 >= argc) { // There is no value after --len.
        usage("Error: Missing value for password length.");
        std::exit(EXIT_FAILURE);
      }

      try { // Try convert the next argument to an integer, else throw an exception.
        int length = std::stoi(argv[++i]);

        if (length < 1) {
          usage("Error: Password length must be longer than 0.");
          std::exit(EXIT_FAILURE);
        }

        run_options.pass_length = length;
      } catch (const std::exception&) {
        usage("Error: Invalid value for password length.");
        std::exit(EXIT_FAILURE);
      }
    } else if (std::strcmp(argv[i], "-f") == 0 || std::strcmp(argv[i], "--force") == 0) {
      run_options.force = true;
    } else if (std::strcmp(argv[i], "-l") == 0 || std::strcmp(argv[i], "--lower") == 0) {
      run_options.lower = true;
    } else if (std::strcmp(argv[i], "-u") == 0 || std::strcmp(argv[i], "--upper") == 0) {
      run_options.upper = true;
    } else if (std::strcmp(argv[i], "-d") == 0 || std::strcmp(argv[i], "--digits") == 0) {
      run_options.digits = true;
    } else if (std::strcmp(argv[i], "-o") == 0 || std::strcmp(argv[i], "--logograms") == 0) {
      run_options.logograms = true;
    } else if (std::strcmp(argv[i], "-p") == 0 || std::strcmp(argv[i], "--punctuation") == 0) {
      run_options.punctuation = true;
    } else if (std::strcmp(argv[i], "-q") == 0 || std::strcmp(argv[i], "--quotes") == 0) {
      run_options.quotes = true;
    } else if (std::strcmp(argv[i], "-s") == 0 || std::strcmp(argv[i], "--slashes") == 0) {
      run_options.slashes = true;
    } else if (std::strcmp(argv[i], "-m") == 0 || std::strcmp(argv[i], "--math") == 0) {
      run_options.math = true;
    } else if (std::strcmp(argv[i], "-b") == 0 || std::strcmp(argv[i], "--braces") == 0) {
      run_options.braces = true;
    } else if (std::strcmp(argv[i], "-a") == 0 || std::strcmp(argv[i], "--all-groups") == 0) {
      run_options.all = true;
    } else if (std::strcmp(argv[i], "-v") == 0 || std::strcmp(argv[i], "--verbose") == 0) {
      run_options.verbose = true;
    } else {
      usage("Error: Unknown option '" + std::string(argv[i]) + "'.");
      std::exit(EXIT_FAILURE);
    }
  }
}