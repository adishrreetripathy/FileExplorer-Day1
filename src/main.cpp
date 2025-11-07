#include <iostream>
#include <filesystem>
#include <string>

namespace fs = std::filesystem;

void listFiles(const std::string &path) {
    for (const auto &entry : fs::directory_iterator(path)) {
        std::cout << (entry.is_directory() ? "[DIR] " : "      ");
        std::cout << entry.path().filename().string() << std::endl;
    }
}

int main() {
    std::string currentPath = fs::current_path().string();
    std::string command;

    std::cout << "=== Simple File Explorer ===\n";
    std::cout << "Type 'ls' to list, 'cd <folder>', 'exit' to quit.\n\n";

    while (true) {
        std::cout << currentPath << " > ";
        std::getline(std::cin, command);

        if (command == "exit") break;
        else if (command == "ls") listFiles(currentPath);
        else if (command.rfind("cd ", 0) == 0) {
            std::string newDir = command.substr(3);
            fs::path newPath = currentPath + "/" + newDir;
            if (fs::exists(newPath) && fs::is_directory(newPath)) {
                currentPath = fs::canonical(newPath).string();
            } else {
                std::cout << "Directory not found.\n";
            }
        } else {
            std::cout << "Unknown command.\n";
        }
    }
    return 0;
}

