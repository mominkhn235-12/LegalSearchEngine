#include "src/Autocomplete.h"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    Autocomplete autocomplete;
    const std::vector<std::string> words = {"court", "courtyard", "house"};
    for (const std::string& word : words) {
        autocomplete.insert(word);
    }

    int passed = 0;
    int failed = 0;

    const std::vector<std::string> prefixSuggestions = autocomplete.suggest("cou");
    for (const auto& word : prefixSuggestions) {
    std::cout << "Suggestion: " << word << '\n';
}
    const bool validPrefixPasses =
        std::find(prefixSuggestions.begin(), prefixSuggestions.end(), "court") != prefixSuggestions.end() &&
        std::find(prefixSuggestions.begin(), prefixSuggestions.end(), "courtyard") != prefixSuggestions.end() &&
        std::find(prefixSuggestions.begin(), prefixSuggestions.end(), "house") == prefixSuggestions.end();
    std::cout << (validPrefixPasses ? "PASS" : "FAIL") << " - Valid prefix (cou)\n";
    validPrefixPasses ? ++passed : ++failed;

    const std::vector<std::string> missingPrefixSuggestions = autocomplete.suggest("xyz");
    const bool missingPrefixPasses = missingPrefixSuggestions.empty();
    std::cout << (missingPrefixPasses ? "PASS" : "FAIL") << " - Non-existing prefix (xyz)\n";
    missingPrefixPasses ? ++passed : ++failed;

    const std::vector<std::string> emptyPrefixSuggestions = autocomplete.suggest("");
    std::vector<std::string> sortedEmptyPrefixSuggestions = emptyPrefixSuggestions;
    std::vector<std::string> sortedWords = words;
    std::sort(sortedEmptyPrefixSuggestions.begin(), sortedEmptyPrefixSuggestions.end());
    std::sort(sortedWords.begin(), sortedWords.end());
    const bool emptyPrefixPasses = sortedEmptyPrefixSuggestions == sortedWords;
    std::cout << (emptyPrefixPasses ? "PASS" : "FAIL") << " - Empty prefix returns all inserted words\n";
    emptyPrefixPasses ? ++passed : ++failed;

    std::cout << "\nPassed: " << passed << "\nFailed: " << failed << '\n';
    return failed == 0 ? 0 : 1;
}
