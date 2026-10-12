/**
 * @file options.hpp
 * @brief Running options of passgen and the command-line parser declaration.
 *
 * Declares the RunningOptions struct, which stores what the user asked for,
 * and the function that fills it from the command-line arguments.
 *
 * @author Gabriel Henrique Rocha de Carvalho
 */

#ifndef OPTIONS_HPP
#define OPTIONS_HPP

#include <cstddef>

/**
 * @brief Stores the options received from the command line.
 *
 * The default password length is 7. Character groups and special modes are
 * disabled by default.
 */
struct RunningOptions {
  std::size_t pass_length{7}; ///< Requested password length.
  bool force{false};          ///< Keeps the requested length even if it is shorter than the number of groups.
  bool lower{false};          ///< Includes lowercase letters (`a-z`).
  bool upper{false};          ///< Includes uppercase letters (`A-Z`).
  bool digits{false};         ///< Includes digits (`0-9`).
  bool logograms{false};      ///< Includes logograms (`#$%&@^`~`).
  bool punctuation{false};    ///< Includes punctuation marks (`.,;:`).
  bool quotes{false};         ///< Includes single and double quotes.
  bool slashes{false};        ///< Includes slashes and related symbols (`\\/|_-`).
  bool math{false};           ///< Includes mathematical operators and symbols (`<>*+!?=`).
  bool braces{false};         ///< Includes delimiters (`}{][)(`).
  bool all{false};            ///< Enables all character groups.
  bool verbose{false};        ///< Requests password quality information.
};

/**
 * @brief Validates and parses the execution options.
 *
 * Fills @p run_options with values found in @p argv. Invalid options cause the
 * function to display the help text and terminate the process.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments.
 * @param run_options Structure that receives the parsed options.
 */
void validate_arguments(int argc, char* argv[], RunningOptions& run_options);

#endif
