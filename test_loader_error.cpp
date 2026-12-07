#include "src/DocumentLoader.h"

#include <filesystem>
#include <fstream>
#include <iostream>

int main() {
    namespace fs = std::filesystem;

    const fs::path testDirectory("loader_error_test");
    std::error_code error;
    fs::remove_all(testDirectory, error);
    error.clear();
    fs::create_directories(testDirectory, error);
    if (error) {
        std::cerr << "Could not create test directory: " << error.message() << '\n';
        return 1;
    }

    {
        std::ofstream validFile(testDirectory / "valid.txt");
        if (!validFile) {
            std::cerr << "Could not create valid.txt\n";
            return 1;
        }
        validFile << "Pakistan law";
    }

    // A directory named with a .txt extension cannot be opened as a text file.
    fs::create_directory(testDirectory / "unreadable.txt", error);
    if (error) {
        std::cerr << "Could not create unreadable.txt test entry: " << error.message() << '\n';
        return 1;
    }

    DocumentLoader loader;
    const std::vector<Document> documents = loader.loadDocuments(testDirectory.string());
    std::cout << documents.size() << '\n';
    return 0;
}
