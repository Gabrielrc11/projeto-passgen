#include <algorithm>  // std::shuffle
#include <cstdlib>
#include <iostream>
#include <random>     // std::mt19937, std::random_device, std::uniform_int_distribution
#include <string>
#include <string_view>
#include <cstring>
#include <vector>
#include <cmath>
#include <set>

//== Some default values.
constexpr size_t default_pass_length{ 7 };

/// The 9 groups of characters. Each name is just a number: LOWER = 0, UPPER = 1, ...
enum Group { LOWER, UPPER, DIGITS, LOGOGRAMS, PUNCTUATION, QUOTES, SLASHES, MATH, BRACES };

/// Characters of each group. The position in the array is the group number,
/// so the order here MUST be the same order of the enum above.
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

/// The random generator of the whole program, seeded only once.
std::mt19937 gen{ std::random_device{}() };

/// This struct stores the options passed in via CLI.
struct RunningOptions {
  size_t pass_length{ default_pass_length };
  bool force{ false };
  bool lower { false };
  bool upper { false };
  bool digits { false };
  bool logograms { false };
  bool punctuation { false };
  bool quotes { false };
  bool slashes { false };
  bool math { false };
  bool braces { false };
  bool all { false };
  bool verbose { false };
};

/// Show help screen and error message
void usage(std::string_view msg = "") {
  if (!msg.empty()) {
    std::cerr << msg << "\n\n";
  }

  std::cout << "Options:\n"
            << "  -h, --help          Show this help screen.\n"
            << "  --len <length>      Specify the length of the password (default: 7).\n"
            << "  -f, --force         Force program to preserve the requested password length, even if the number of groups requested is greater than the password length.\n"
            << "  -l, --lower         Add random characters from [a-z] to the password.\n"
            << "  -u, --upper         Add random characters from [A-Z] to the password.\n"
            << "  -d, --digits        Add random characters from [0-9] to the password.\n"
            << "  -o, --logograms     Add random characters from [#$%&@^`~] to the password.\n"
            << "  -p, --punctuation   Add random characters from [.,;:] to the password.\n"
            << "  -q, --quotes        Add random characters from [\"'] to the password.\n"
            << "  -s, --slashes       Add random characters from [\\/|_-] to the password.\n"
            << "  -m, --math          Add random characters from [*+!?=] to the password.\n"
            << "  -b, --braces        Add random characters from [{}[]()] to the password.\n"
            << "  -a, --all-groups    Add random characters from all the above groups to the password.\n"
            << "  -v, --verbose       Prints extra information besides the password.\n";
}

/*! 
 * @brief Validates and parses the command-line arguments.
 *
 * Each supported flag updates the corresponding field of @p run_options.
 * Invalid flags or values print the help text and abort execution.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments.
 * @param run_options Output structure filled from the parsed arguments.
 */
void validate_arguments(int argc, char* argv[], RunningOptions& run_options) {
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "-h") == 0 || std::strcmp(argv[i], "--help") == 0) {
      usage();
      exit(EXIT_SUCCESS);
    } else if (std::strcmp(argv[i], "--len") == 0) {
      try { // Try convert the next argument to an integer, else throw an exception.
        run_options.pass_length = std::stoi(argv[++i]);
        
        if (run_options.pass_length < 1) {
          usage("Error: Password length must be longer than 0.");
          exit(EXIT_FAILURE);
        }
      } catch (const std::exception&) {
        usage("Error: Invalid value for password length.");
        exit(EXIT_FAILURE);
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
      exit(EXIT_FAILURE);
    }
  }
}

/*!
 * @brief Rolls a "dice" with n faces, returning a value in [0, n - 1].
 *
 * @param n How many possible values (must be > 0).
 * @return A random index in [0, n - 1].
 */
size_t random_index(size_t n) {
  std::uniform_int_distribution<size_t> distrib(0, n - 1);
  return distrib(gen);
}

/*!
 * @brief Builds the list of groups the user asked for.
 *
 * Rules applied here:
 *  - --all-groups turns on all 9 groups;
 *  - if no group was requested, only the lower case group is used.
 * Each group appears at most once, even if the user typed it several times,
 * because the options are booleans.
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

/*!
 * @brief Picks n random characters from a group, avoiding repetitions.
 *
 * The group is shuffled and the first characters are taken, so they are all
 * distinct. If n is bigger than the group size, a new shuffled "pass" over the
 * group is started, so a character is only repeated after all the others of
 * the group have been used.
 *
 * @param chars The characters of the group.
 * @param n How many characters to pick.
 * @return A string with the n chosen characters.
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

/*!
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
 * @return The generated password.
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

/*! 
 * @brief Prints a simple heuristic estimate of the password quality.
 *
 * The function computes the number of distinct characters and an entropy-based
 * score for the selected character groups.
 *
 * @param password Generated password whose quality is evaluated.
 * @param run_options Character groups used to compute the entropy estimate.
 */
void password_quality(std::string_view password, const RunningOptions& run_options) {
  int r = 0;

  for (int group : active_groups(run_options)) {
    r += group_chars[group].size();
  }

  int entropy = password.length() * std::log2(r);
  std::set<char> variability(password.begin(), password.end());

  std::cout << ">>> Variability (distinct characters in the password) is: " << variability.size() << "\n";
  
  if (entropy <= 25) {
    std::cout << "    Password strength: Very Weak"  << "\n";
  } else if (entropy > 25 && entropy <= 45) {
    std::cout << "    Password strength: Weak"  << "\n";
  } else if (entropy > 45 && entropy <= 80) {
    std::cout << "    Password strength: Good"  << "\n";
  } else if (entropy > 80 && entropy <= 100) {
    std::cout << "    Password strength: Strong"  << "\n";
  } else if (entropy > 100 && entropy <= 120) {
    std::cout << "    Password strength: Very Strong"  << "\n";
  } else {
    std::cout << "    Password strength: Excellent"  << "\n";
  }

  std::cout << "    Entropy: " << entropy << " bits" << "\n";
}

int main(int argc, char* argv[]) {
  RunningOptions run_options;  // Stores incoming arguments.

  // (1) Validate command line arguments.
  std::cout << "Welcome to passgen v 1.0, © DIMAp 2025\n\n";
  validate_arguments(argc, argv, run_options);
  // (2) Generate password.
  auto password = generate_password(run_options);
  std::cout << ">>> The generated password is:\n" << password << "\n\n";
  // (3) Show password quality if requested.
  if (run_options.verbose) {
    password_quality(password, run_options);
  }

  return EXIT_SUCCESS;
}
