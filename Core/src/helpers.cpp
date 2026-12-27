#include "../includes/helpers.hpp"
#include <algorithm>
#include <system_error>
namespace KiloSift{

    Tracker DirScan::scan_files(const std::filesystem::path& targetDirectory, 
        const std::filesystem::path& masterFolder)
    {
        Tracker files;
        std::error_code err;

        std::filesystem::path master;
        if (!masterFolder.empty())
        {
            master = std::filesystem::weakly_canonical(masterFolder, err);
            if (err)
            {
                master.clear();
                err.clear();
            }
            else
            {
                const std::filesystem::path target = std::filesystem::weakly_canonical(targetDirectory, err);
                if (!err && master == target)
                {
                    return files;
                }
                err.clear();
            }
        }

        std::filesystem::directory_iterator it(
            targetDirectory,
            std::filesystem::directory_options::skip_permission_denied,
            err);
        if (err)
        {
            files.failedMoves.push_back(targetDirectory);
            return files;
        }

        const std::filesystem::directory_iterator end;
        while (it != end)
        {
            const auto& entry = *it;
            const auto& currentPath = entry.path();

            bool isMasterEntry = false;
            if (!master.empty())
            {
                err.clear();
                const std::filesystem::path current = std::filesystem::weakly_canonical(currentPath, err);
                if (!err && master == current)
                {
                    isMasterEntry = true;
                }
                err.clear();
            }

            if (isMasterEntry)
            {
                files.skipped++;
            }
            else
            {
                err.clear();
                const auto status = entry.symlink_status(err);
                if (err)
                {
                    files.failedMoves.push_back(currentPath);
                    err.clear();
                }
                else if (!std::filesystem::is_regular_file(status))
                {
                    files.skipped++;
                }
                else
                {
                    files.files.push_back(currentPath); //adds current path to the vector of paths
                }
            }

            it.increment(err);
            if (err)
            {
                files.failedMoves.push_back(targetDirectory);
                break;
            }
        }
        
        return files;
    }
    std::string extract_uppercase_ext(const std::filesystem::path& filePath)
    {
        std::string extension = filePath.extension().string();

        if (extension.empty()) 
        {
            return "";  //Checks whether the extension string is empty and aborts the function if it is to avoid errors
        }
        
        extension.erase(0, 1);
        std::transform(extension.begin(), extension.end(), extension.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); }); // converts the entire string to uppercase
        

        return extension;

    }
    Tracker Sorting::sort(const std::filesystem::path ProgramPath, Tracker result,const std::filesystem::path& targetDir, const std::filesystem::path& masterFolder)
    {
        std::error_code err;

        const std::filesystem::path master =
        masterFolder.empty() ? (targetDir / "Sorted Files") : masterFolder; // the / is pretty much an operator thats in paths aka / or \ | ignore//
        
        std::filesystem::create_directories(master, err);

        if(err)
        {
            result.failedMoves.push_back(master);
            return result;
        }

        DirScan scanner;
        const Tracker scan = scanner.scan_files(targetDir, master);
        result.skipped = scan.skipped;

        for(const auto& currentPath : scan.files)
        {
            const std::string nameext = extract_uppercase_ext(currentPath);
            if(nameext.empty()) // skips if the string is empty
            {
                result.skipped++;   
                continue;
            }

            if(currentPath == ProgramPath)
            {
                continue;
            }
            
            const std::filesystem::path destination = master / nameext;  // will be used to create a directory with each named extension
            
            err.clear();
            
            std::filesystem::create_directories(destination, err);  //creates extension named directory
            
            if (err) // if theres an error it will add the path to failed moves and move onto the next file
            {
                result.failedMoves.push_back(currentPath);
                continue;
            }

            const std::filesystem::path dest_Path = destination / currentPath.filename(); //makes a path using destination and the filename of the current file
            err.clear();
            if (std::filesystem::exists(dest_Path) || err) 
            {
                result.failedMoves.push_back(currentPath);
                continue;
            }

            err.clear();
            std::filesystem::rename(currentPath, dest_Path, err);
            if (err) 
            {
                result.failedMoves.push_back(currentPath);
                continue;
            }

            result.movedSuccess++;
        }

        return result;





    }


};