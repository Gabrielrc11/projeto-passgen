#ifndef QUALITY_HPP
#define QUALITY_HPP

#include <string_view>

/**
 * @brief Displays the password's variability, estimated strength, and entropy.
 *
 * @param password Password to evaluate.
 * @param character_count Number of possible characters in the character set used.
 */
void password_quality(std::string_view password, std::size_t character_count);

#endif