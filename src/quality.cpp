#include "quality.hpp"

#include <cmath>
#include <iostream>
#include <set>
#include <string>
#include <vector>

/**
 * @brief Calculates and displays password quality indicators.
 *
 * Estimated entropy is calculated as the password length multiplied by the
 * base-2 logarithm of the available character set size. The function also
 * reports the number of distinct characters and classifies the estimated
 * password strength.
 *
 * @param password Password to evaluate.
 * @param character_count Number of possible characters in the character set used.
 */
void password_quality(std::string_view password, std::size_t character_count) {
  const int entropy = static_cast<int>(password.length() * std::log2(character_count));
  const std::set<char> variability(password.begin(), password.end());

  std::cout << ">>> Variability (distinct characters in the password) is: " << variability.size() << "\n";

  if (entropy <= 25) {
    std::cout << "    Password strength: Very Weak\n";
  } else if (entropy <= 45) {
    std::cout << "    Password strength: Weak\n";
  } else if (entropy <= 80) {
    std::cout << "    Password strength: Good\n";
  } else if (entropy <= 100) {
    std::cout << "    Password strength: Strong\n";
  } else if (entropy <= 120) {
    std::cout << "    Password strength: Very Strong\n";
  } else {
    std::cout << "    Password strength: Excellent\n";
  }
  std::cout << "    Entropy: " << entropy << " bits\n";
}
