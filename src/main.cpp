#include <cstdlib>
#include <iostream>
#include <string>
#include <string_view>
#include <cstring>

//== Some default values.
constexpr size_t default_pass_length{ 7 };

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

/// Validates and parses the command line arguments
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
    }
  }
}

std::string generate_password(const RunningOptions& run_options) {
  // TODO Add your code here.
  std::string password;

  return password;
}

std::string password_quality(std::string_view password) {
  // TODO Add your code here
  return "Weak";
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
    std::cout << ">>> Password strength: " << password_quality(password) << "\n\n";
  }

  return EXIT_SUCCESS;
}
