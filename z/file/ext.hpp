#pragma once
/// @file ext.hpp

#include "../core/string.hpp"

namespace z::file {

/**
 * @brief Get the extension of a file name.
 *
 * For example, given a file `/path/to/file.ext`, this function will output `.ext`.
 * If the file does not have an extension, an empty string is returned.
 *
 * @param path The file name.
 * @return The file extension.
 */
zpath ext(const zpath &path) noexcept;

} // namespace z::file
