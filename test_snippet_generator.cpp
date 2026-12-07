#include "src/SnippetGenerator.h"

#include <iostream>
#include <string>
#include <vector>

namespace {
void reportTest(const std::string& name, bool passed, int& passCount, int& failCount) {
    std::cout << (passed ? "PASS" : "FAIL") << " - " << name << '\n';
    passed ? ++passCount : ++failCount;
}
} // namespace

int main() {
    const SnippetGenerator generator;
    const std::string red = "\033[1;31m";
    const std::string reset = "\033[0m";
    int passed = 0;
    int failed = 0;

    const std::string basicSnippet = generator.generate(
        "The court granted bail to the accused.", {"court"});
    const bool basicPasses = basicSnippet.find("court") != std::string::npos &&
        basicSnippet.find(red + "court" + reset) != std::string::npos;
    reportTest("Basic highlighting", basicPasses, passed, failed);

    const std::string caseInsensitiveSnippet = generator.generate(
        "The Supreme COURT granted bail.", {"court"});
    const bool caseInsensitivePasses =
        caseInsensitiveSnippet.find(red + "COURT" + reset) != std::string::npos;
    reportTest("Case-insensitive matching", caseInsensitivePasses, passed, failed);

    const std::string missingTermSnippet = generator.generate(
        "The court granted bail.", {"murder"});
    reportTest("Missing search term", missingTermSnippet.empty(), passed, failed);

    const std::string earlyContent =
        "The accused was charged with murder under section 302. " +
        std::string(70, 'x') + " The court granted bail.";
    const std::string earliestSnippet = generator.generate(
        earlyContent, {"court", "murder"});
    const bool earliestPasses =
        earliestSnippet.find(red + "murder" + reset) != std::string::npos &&
        earliestSnippet.find("The accused") == 0 &&
        earliestSnippet.find("court") == std::string::npos;
    reportTest("Earliest matching term", earliestPasses, passed, failed);

    std::cout << "\nPassed: " << passed << "\nFailed: " << failed << '\n';
    return failed == 0 ? 0 : 1;
}
