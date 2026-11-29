#include "list.hpp"

#if defined(__linux__)
#include <dirent.h>
#elif defined(_WIN32)
#include <windows.h>
#else
#warning file::list is incompatible with this OS! Please create a pull request or open an issue on GitHub.
#endif

namespace z {
namespace file {

/**
 * @brief State management struct for directory scanning generators.
 */
struct dirscan {
#if defined(__linux__)
	/// Directory handle.
	DIR *dpdf;
	/// File handle.
	dirent *epdf;
	/// The file type to filter by.
	zpath fileType;
#elif defined(_WIN32)
	/// Directory handle.
	WIN32_FIND_DATA fd;
	/// File handle.
	HANDLE hFind;
#endif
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

#if defined(_WIN32)
	searchPath += "/*.";
	searchPath += fileType;

	WIN32_FIND_DATA fd;
	HANDLE hFind = FindFirstFile(searchPath.cstring(), &fd);

	return core::generator<zpath, dirscan *>(
		new dirscan{
			fd,
			hFind,
			false,
			showAll,
		},
		[](auto &state) -> std::optional<zstring> {
			if (!state) {
				return {};
			}
			state->used = true;

			while (state->hFind != INVALID_HANDLE_VALUE) {
				if (state->fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
					FindNextFile(state->hFind, &state->fd);
					continue;
				}

				if (!state->showAll && state->fd.cFileName[0] == '.') {
					continue;
				}

				const zpath filename(state->fd.cFileName);
				FindNextFile(state->hFind, &state->fd);

				return filename;
			}

			if (state->hFind != INVALID_HANDLE_VALUE) {
				FindClose(state->hFind);
				state->hFind = INVALID_HANDLE_VALUE;
			}
			delete state;
			state = nullptr;
			return {};
		});
#else
	return core::generator<zpath, dirscan *>(
		new dirscan{
			opendir((char *)searchPath.cstring()),
			nullptr,
			fileType,
			false,
			showAll,
		},
		[](auto &state) -> std::optional<zstring> {
			if (!state) {
				return {};
			}
			state->used = true;

			// Get the next file
			while (state->dpdf && (state->epdf = readdir(state->dpdf))) {
				if (state->epdf->d_type == DT_DIR) {
					continue;
				}

				const zpath filename(state->epdf->d_name);

				if (state->fileType != '*' && !filename.endsWith('.'_zs + state->fileType)) {
					continue;
				}

				if (!state->showAll && filename[0] == '.') {
					continue;
				}

				return filename;
			}

			if (state->dpdf) {
				closedir(state->dpdf);
				state->dpdf = nullptr;
			}
			delete state;
			state = nullptr;
			return {};
		});
#endif
}

core::generator<zpath, dirscan *> listDirs(const zpath &dir, bool showAll) noexcept {
	core::array<zpath> output;

	zpath searchPath = dir;

	if (!dir.length()) {
		searchPath += "./";
	} else {
		searchPath += "/";
	}

#if defined(_WIN32)
	searchPath += "/*";

	WIN32_FIND_DATA fd;
	HANDLE hFind = FindFirstFile(searchPath.cstring(), &fd);

	return core::generator<zpath, dirscan *>(
		new dirscan{
			fd,
			hFind,
			false,
			showAll,
		},
		[](auto &state) -> std::optional<zstring> {
			if (!state) {
				return {};
			}
			state->used = true;

			while (state->hFind != INVALID_HANDLE_VALUE) {
				if (state->fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
					FindNextFile(state->hFind, &state->fd);
					continue;
				}

				if (!state->showAll && state->fd.cFileName[0] == '.') {
					continue;
				}

				const zpath filename(state->fd.cFileName);
				FindNextFile(state->hFind, &state->fd);

				return filename;
			}

			if (state->hFind != INVALID_HANDLE_VALUE) {
				FindClose(state->hFind);
				state->hFind = INVALID_HANDLE_VALUE;
			}
			delete state;
			state = nullptr;
			return {};
		});
#else
	return core::generator<zpath, dirscan *>(
		new dirscan{
			opendir((char *)searchPath.cstring()),
			nullptr,
			"",
			false,
			showAll,
		},
		[](auto &state) -> std::optional<zstring> {
			if (!state) {
				return {};
			}
			state->used = true;

			// Get the next file
			while (state->dpdf && (state->epdf = readdir(state->dpdf))) {
				if (state->epdf->d_type != DT_DIR) {
					continue;
				}

				const zpath filename(state->epdf->d_name);

				if (!state->showAll && filename[0] == '.') {
					continue;
				}

				return filename;
			}

			if (state->dpdf) {
				closedir(state->dpdf);
				state->dpdf = nullptr;
			}
			delete state;
			state = nullptr;
			return {};
		});
#endif
}

} // namespace file
} // namespace z
