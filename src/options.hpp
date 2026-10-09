#ifndef OPTIONS_HPP
#define OPTIONS_HPP

#include <cstddef>

/// This struct stores the options passed in via CLI.
struct RunningOptions {
  std::size_t pass_length{7};
  bool force{false};
  bool lower{false};
  bool upper{false};
  bool digits{false};
  bool logograms{false};
  bool punctuation{false};
  bool quotes{false};
  bool slashes{false};
  bool math{false};
  bool braces{false};
  bool all{false};
  bool verbose{false};
};

void validate_arguments(int argc, char* argv[], RunningOptions& run_options);

#endif