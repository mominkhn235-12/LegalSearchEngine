#include "src/SearchModule.h"

#include <iostream>
#include <string>
#include <unordered_map>

int main() {
    const std::unordered_map<std::string, std::unordered_map<int, int>> index = {
        {"court", {{1, 1}, {2, 1}}}
    };

    SearchModule searchModule(index);
    const auto exactResults = searchModule.search("court");
    const auto partialResults = searchModule.search("cour");
    const auto noResults = searchModule.search("xyz");

    std::cout << "search(\"court\"): " << exactResults.size() << " results\n";
    std::cout << "search(\"cour\"): " << partialResults.size() << " results\n";
    std::cout << "search(\"xyz\"): " << noResults.size() << " results\n";
    return 0;
}
