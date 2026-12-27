#pragma once
#include "KiloSiftNS.hpp"
#include <filesystem>
#include <vector>
#include <cstddef>

namespace KiloSift {

	struct Tracker{
		std::size_t movedSuccess = 0;
		std::size_t skipped = 0;
		std::vector<std::filesystem::path> failedMoves;
		std::vector<std::filesystem::path> files;
	};
	class DirScan{
		public:
		static Tracker scan_files(const std::filesystem::path& targetDirectory,
        const std::filesystem::path& master_folder);
	};

	class Sorting{
		public:
			static Tracker sort(const std::filesystem::path ProgramPath, Tracker result, const std::filesystem::path& target_dir,
        	const std::filesystem::path& master_folder);

			static std::string ExtractUpperExt(const std::filesystem::path& filePath);
	};

}
//Everything defined in helpers.cpp in src



