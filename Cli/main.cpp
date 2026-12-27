#include "KiloSiftNS.hpp"
#include "helpers.hpp"
#include <filesystem>
#include <iostream>
#include <string>
#include <windows.h>

int main(int argc, char* argv[])
{
    std::string command;
    std::cout << "Type --Sort to begin sorting! ";
    std::getline(std::cin,command);
    while(command != "--Sort")
    {
        std::cout << "\nInvalid Command!";
        Sleep(3000);
        system("cls");
        std::cout << "Type --Sort to begin sorting! ";
        std::getline(std::cin,command);
    }

    std::filesystem::path target = std::filesystem::current_path();
    std::filesystem::path masterFolder = target / "Sorted Files";
    std::filesystem::path programPath = argv[0];

    KiloSift::Tracker scan = KiloSift::DirScan::scan_files(target, masterFolder);
    KiloSift::Tracker result = KiloSift::Sorting::sort(programPath,scan ,target, masterFolder);
    std::cout << "\nScanned: " << scan.files.size()
              << " | Moved: " << result.movedSuccess
              << " | Skipped: " << result.skipped
              << " | Failed: " << result.failedMoves.size() << "\n";

    for (const std::filesystem::path& path : result.failedMoves)
    {
        std::cout << "Failed: " << path.string() << "\n";
    }

    std::cout << "Type exit to quit! ";
    std::getline(std::cin,command);
    
    while(command != "exit")
    {
        std::getline(std::cin,command);
    }


    return 0;
}