#pragma once

#include "../core/string.hpp"

namespace z::system::cpu {

/**
 * @brief Get the CPU vendor.
 * @return A string containing the vendor CPU id.
 * @threadsafe_function_yes
 */
zstring vendor() noexcept;

/**
 * @brief Get the number of logical cores.
 * @return The number of cores on this machine.
 * @threadsafe_function_yes
 */
int count() noexcept;

} // namespace z::system::cpu
