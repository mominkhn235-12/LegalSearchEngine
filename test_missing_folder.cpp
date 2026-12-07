#include "src/DocumentLoader.h"

#include <iostream>

int main() {
    DocumentLoader loader;
    const std::vector<Document> documents = loader.loadDocuments("missing_test_folder");

    std::cout << documents.size() << '\n';
    return documents.empty() ? 0 : 1;
}
