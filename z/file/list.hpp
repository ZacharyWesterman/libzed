#pragma once

#include "../core/generator.hpp"
#include "../core/string.hpp"

namespace z {
namespace file {

/**
 * @brief State management struct for directory scanning generators.
 */
struct dirscan;

/**
 * @brief List all files of a given type
 * in the given directory.
 *
 * This function is meant to be a
 * platform-independent way of allowing the user
 * to get a list of all files in the given
 * directory with the given file extension.
 *
 * @param dir the working directory. If \b dir is \b "",
 * then it is assumed to be the current working directory.
 *
 * @param ext the file extension. If an empty string,
 * then all files are accepted. Otherwise, specifying an ext
 * (including the dot, e.g. `.png`) will match all files that
 * end with that text.
 *
 * @param showAll flag specifying whether to include
 * hidden files in the output.
 *
 * @return A generator that will list all files of the given type in the given directory.
 */
core::generator<zpath, dirscan *> listFiles(const zpath &dir, const zpath &ext = "", bool showAll = true) noexcept;

/**
 * @brief List all sub-directories
 * in the given directory.
 *
 * This function is meant to be a
 * platform-independent way of allowing the user
 * to get a list of all sub-directories in the given
 * directory with the given file extension.
 *
 * @param dir the working directory. If \b dir is \b "",
 * then it is assumed to be the current working directory.
 *
 * @param showAll flag specifying whether to include
 * hidden directories in the output.
 *
 * @return A generator that will list all directories in the given directory.
 */
core::generator<zpath, dirscan *> listDirs(const zpath &dir, bool showAll = false) noexcept;
} // namespace file
} // namespace z
