#include "list.hpp"
#include <filesystem>

namespace fs = std::filesystem;

namespace z {
namespace file {

/**
 * @brief State management struct for directory scanning generators.
 */
struct dirscan {
	/// The directory iterator.
	fs::directory_iterator iter;
	/// The type of file to list.
	zpath fileType;
	/// Whether to include hidden files in the output.
	bool showAll;
	/// Whether the directory has been opened yet.
	bool used;
};

core::generator<zpath, dirscan *> listFiles(const zpath &dir, const zpath &fileType, bool showAll) noexcept {
	core::array<zpath> output;

	zpath searchPath = dir;

	if (!dir.length()) {
		searchPath += "./";
	} else {
		searchPath += "/";
	}

	return core::generator<zpath, dirscan *>(
		new dirscan{
			fs::directory_iterator(searchPath.cstring()),
			fileType,
			showAll,
			false,
		},
		[](auto &state) -> std::optional<zstring> {
			if (!state) {
				return {};
			}
			state->used = true;

			while (true) {
				if (state->iter == end(state->iter)) {
					delete state;
					state = nullptr;
					return {};
				}

				const auto entry = *state->iter;
				state->iter++;

				if (entry.is_directory()) {
					continue;
				}

				const zpath filename = entry.path().string();

				if (!state->showAll && filename[0] == '.') {
					continue;
				}

				if (state->fileType != '*' && !filename.endsWith('.'_zs + state->fileType)) {
					continue;
				}

				return filename;
			}
		});
}

core::generator<zpath, dirscan *> listDirs(const zpath &dir, bool showAll) noexcept {
	core::array<zpath> output;

	zpath searchPath = dir;

	if (!dir.length()) {
		searchPath += "./";
	} else {
		searchPath += "/";
	}

	return core::generator<zpath, dirscan *>(
		new dirscan{
			fs::directory_iterator(searchPath.cstring()),
			"",
			showAll,
			false,
		},
		[](auto &state) -> std::optional<zstring> {
			if (!state) {
				return {};
			}
			state->used = true;

			while (true) {
				if (state->iter == end(state->iter)) {
					delete state;
					state = nullptr;
					return {};
				}

				const auto entry = *state->iter;
				state->iter++;

				if (!entry.is_directory()) {
					continue;
				}

				const zpath filename = entry.path().string();

				if (!state->showAll && filename[0] == '.') {
					continue;
				}

				return filename;
			}
		});
}

} // namespace file
} // namespace z
