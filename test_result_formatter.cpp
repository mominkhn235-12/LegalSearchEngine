#include "src/ResultFormatter.h"

#include <iostream>
#include <sstream>
#include <streambuf>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {
std::string captureDisplay(
    const ResultFormatter& formatter,
    const std::vector<std::pair<int, int>>& rankedResults,
    const std::unordered_map<int, std::string>& documentNames,
    const std::unordered_map<int, std::string>& documentSnippets) {
    std::ostringstream capturedOutput;
    std::streambuf* originalBuffer = std::cout.rdbuf(capturedOutput.rdbuf());
    formatter.display(rankedResults, documentNames, documentSnippets);
    std::cout.rdbuf(originalBuffer);
    return capturedOutput.str();
}

bool contains(const std::string& output, const std::string& expected) {
    return output.find(expected) != std::string::npos;
}
} // namespace

int main() {
    const ResultFormatter formatter;
    int passed = 0;
    int failed = 0;

    const std::vector<std::pair<int, int>> normalResults = {{12, 8}, {27, 5}};
    const std::unordered_map<int, std::string> normalNames = {
        {12, "contract.pdf"}, {27, "statute.pdf"}
    };
    const std::unordered_map<int, std::string> normalSnippets = {
        {12, "The contract term applies."}, {27, "This statute governs the matter."}
    };
    const std::string normalOutput =
        captureDisplay(formatter, normalResults, normalNames, normalSnippets);
    const bool normalPasses =
        contains(normalOutput, "contract.pdf") && contains(normalOutput, "Document ID: 12") &&
        contains(normalOutput, "Relevance score: 8") &&
        contains(normalOutput, "The contract term applies.") &&
        contains(normalOutput, "statute.pdf") && contains(normalOutput, "Document ID: 27") &&
        contains(normalOutput, "Relevance score: 5") &&
        contains(normalOutput, "This statute governs the matter.");
    std::cout << (normalPasses ? "PASS" : "FAIL") << " - Normal results\n";
    normalPasses ? ++passed : ++failed;

    const std::string emptyOutput = captureDisplay(formatter, {}, {}, {});
    const bool emptyPasses = contains(emptyOutput, "No results found.");
    std::cout << (emptyPasses ? "PASS" : "FAIL") << " - Empty results\n";
    emptyPasses ? ++passed : ++failed;

    const std::vector<std::pair<int, int>> missingResults = {{99, 3}};
    const std::string missingOutput =
        captureDisplay(formatter, missingResults, {}, {});
    const bool missingPasses = contains(missingOutput, "Unknown document") &&
        contains(missingOutput, "Snippet unavailable.");
    std::cout << (missingPasses ? "PASS" : "FAIL") << " - Missing information\n";
    missingPasses ? ++passed : ++failed;

    std::cout << "\nPassed: " << passed << "\nFailed: " << failed << '\n';
    return failed == 0 ? 0 : 1;
}
