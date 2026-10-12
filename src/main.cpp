/**
 * @file main.cpp
 * @brief Entry point and password generator of passgen.
 *
 * This file holds the character groups, the random number helpers and the
 * functions that build the password. The command-line parsing lives in
 * options.cpp and the password quality evaluation in quality.cpp.
 *
 * @author Gabriel Henrique Rocha de Carvalho
 * @author Jônatas Silva Soares
 */

#include "options.hpp"
#include "quality.hpp"

#include <algorithm>  // std::shuffle
#include <cstdlib>
#include <iostream>
#include <random>     // std::mt19937, std::random_device, std::uniform_int_distribution
#include <string>
#include <vector>

/**
 * @brief The 9 groups of characters a password can be built from.
 *
 * Each name is just a number (LOWER = 0, UPPER = 1, ..., BRACES = 8), so a
 * group can be used directly as an index of the #group_chars array.
 */
enum Group { LOWER, UPPER, DIGITS, LOGOGRAMS, PUNCTUATION, QUOTES, SLASHES, MATH, BRACES };

/**
 * @brief Characters that belong to each group.
 *
 * The position in the array is the group number, e.g. group_chars[DIGITS] is
 * "0123456789".
 *
 * @warning The order of the strings MUST be the same order of the #Group enum.
 */
const std::string group_chars[]{
  "abcdefghijklmnopqrstuvwxyz",  // LOWER
  "ABCDEFGHIJKLMNOPQRSTUVWXYZ",  // UPPER
  "0123456789",                  // DIGITS
  "#$%&@^`~",                    // LOGOGRAMS
  ".,;:",                        // PUNCTUATION
  "\"'",                         // QUOTES
  "\\/|_-",                      // SLASHES
  "<>*+!?=",                     // MATH
  "}{][)(",                      // BRACES
};

/**
 * @brief Random number generator shared by the whole program.
 *
 * It is a Mersenne Twister engine seeded a single time, at program start, with
 * a value from std::random_device. Every random choice of the generator uses
 * this same engine.
 */
std::mt19937 gen{ std::random_device{}() };

/**
 * @brief Rolls a "dice" with n faces, returning a value in [0, n - 1].
 *
 * Every value has the same probability of being drawn. The result starts at 0
 * so it can be used as an index of a container with n elements.
 *
 * @param n How many possible values.
 * @return A random index in [0, n - 1].
 *
 * @pre n must be greater than 0.
 */
size_t random_index(size_t n) {
  std::uniform_int_distribution<size_t> distrib(0, n - 1);
  return distrib(gen);
}

/**
 * @brief Builds the list of groups the user asked for.
 *
 * Rules applied here:
 *  - --all-groups turns on all 9 groups;
 *  - if no group was requested, only the lower case group is used.
 *
 * Each group appears at most once, even if the user typed it several times,
 * because the options are booleans. The groups are returned in the order of
 * the #Group enum.
 *
 * @param run_options The options read from the command line.
 * @return The list of active groups (never empty).
 */
std::vector<Group> active_groups(const RunningOptions& run_options) {
  std::vector<Group> groups;
  if (run_options.all or run_options.lower) { groups.push_back(LOWER); }
  if (run_options.all or run_options.upper) { groups.push_back(UPPER); }
  if (run_options.all or run_options.digits) { groups.push_back(DIGITS); }
  if (run_options.all or run_options.logograms) { groups.push_back(LOGOGRAMS); }
  if (run_options.all or run_options.punctuation) { groups.push_back(PUNCTUATION); }
  if (run_options.all or run_options.quotes) { groups.push_back(QUOTES); }
  if (run_options.all or run_options.slashes) { groups.push_back(SLASHES); }
  if (run_options.all or run_options.math) { groups.push_back(MATH); }
  if (run_options.all or run_options.braces) { groups.push_back(BRACES); }

  if (groups.empty()) {
    groups.push_back(LOWER);
  }
  return groups;
}

/**
 * @brief Picks n random characters from a group, avoiding repetitions.
 *
 * The group is shuffled and the first characters are taken, so they are all
 * distinct. If n is bigger than the group size, a new shuffled "pass" over the
 * group is started, so a character is only repeated after all the others of
 * the group have been used.
 *
 * Example: picking 3 characters from "}{][)(" may give ")[{", and picking 9
 * gives the 6 characters in random order followed by 3 more distinct ones.
 *
 * @param chars The characters of the group.
 * @param n How many characters to pick.
 * @return A string with the n chosen characters.
 *
 * @pre chars must not be empty.
 */
std::string pick_from_group(const std::string& chars, size_t n) {
  std::string result;
  while (result.size() < n) {
    std::string pass{ chars };
    std::shuffle(pass.begin(), pass.end(), gen);
    // substr stops at the end of the string if we ask for more than it has.
    result += pass.substr(0, n - result.size());
  }
  return result;
}

/**
 * @brief Generates a password according to the options.
 *
 * Steps:
 *  1. Find the active groups and the final length. Without --force the length
 *     grows to the number of groups, so every group contributes. With --force
 *     the length is kept and the contributing groups are drawn at random.
 *  2. Decide how many characters each group gives: 1 each, and every extra
 *     character goes to a random group that still has unused characters.
 *  3. Pick the characters of each group (without repetition when possible).
 *  4. Shuffle the whole password, so the groups are mixed.
 *
 * @param run_options The options read from the command line.
 * @return The generated password. Its length is run_options.pass_length,
 *         except when that is smaller than the number of groups and --force
 *         was not given: then it is the number of groups.
 *
 * @pre run_options.pass_length must be greater than 0.
 *
 * @see active_groups()
 * @see pick_from_group()
 */
std::string generate_password(const RunningOptions& run_options) {
  // (1) Groups and final length.
  auto groups = active_groups(run_options);
  size_t length = run_options.pass_length;
  if (length < groups.size()) {
    if (run_options.force) {
      std::shuffle(groups.begin(), groups.end(), gen);
      groups.resize(length);  // keep only the first `length` groups
    } else {
      length = groups.size();
    }
  }

  // (2) How many characters each group gives. counts[i] belongs to groups[i].
  std::vector<size_t> counts(groups.size(), 1);
  for (size_t extra{ groups.size() }; extra < length; ++extra) {
    // Candidates: groups that still have characters not used yet.
    std::vector<size_t> candidates;
    for (size_t i{ 0 }; i < groups.size(); ++i) {
      if (counts[i] < group_chars[groups[i]].size()) {
        candidates.push_back(i);
      }
    }
    // If every group is exhausted, any group can repeat.
    if (candidates.empty()) {
      for (size_t i{ 0 }; i < groups.size(); ++i) {
        candidates.push_back(i);
      }
    }
    ++counts[candidates[random_index(candidates.size())]];
  }

  // (3) Collect the characters of each group.
  std::string password;
  for (size_t i{ 0 }; i < groups.size(); ++i) {
    password += pick_from_group(group_chars[groups[i]], counts[i]);
  }

  // (4) Mix the groups inside the password.
  std::shuffle(password.begin(), password.end(), gen);
  return password;
}

/**
 * @brief Entry point: reads the options, generates the password and shows it.
 *
 * Without --verbose only the password is printed. With --verbose the welcome
 * message and the password quality are printed too.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments.
 * @return EXIT_SUCCESS. On invalid arguments the program ends earlier, inside
 *         validate_arguments(), with EXIT_FAILURE.
 */
int main(int argc, char* argv[]) {
  RunningOptions run_options;  // Stores incoming arguments.

  // (1) Validate command line arguments.
  validate_arguments(argc, argv, run_options);
  // (2) Generate password.
  auto password = generate_password(run_options);
  // (3) Show the password. Extra information only if requested.
  if (run_options.verbose) {
    std::cout << "-- Welcome to passgen v 1.0, © UFRN --\n\n";
    std::cout << ">>> The generated password is:\n" << password << "\n\n";

    std::size_t character_count = 0;
    for (std::size_t i = 0; i < active_groups(run_options).size(); ++i) {
      character_count += group_chars[active_groups(run_options)[i]].size();
    }
    password_quality(password, character_count);
  } else {
    std::cout << password << "\n";
  }

  return EXIT_SUCCESS;
}
