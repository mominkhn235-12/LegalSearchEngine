#include "SnippetGenerator.h"

#include <algorithm>
#include <cctype>

using namespace std;

namespace {
string lowercase(const string& text) {
    string result = text;
    transform(result.begin(), result.end(), result.begin(), [](unsigned char character) {
        return static_cast<char>(tolower(character));
    });
    return result;
}

bool isWordCharacter(char character) {
    return isalnum(static_cast<unsigned char>(character)) != 0;
}
} // namespace

string SnippetGenerator::generate(
    const string& documentContent,
    const vector<string>& queryTerms) const {
    const string lowercaseContent = lowercase(documentContent);
    vector<string> lowercaseTerms;
    for (const string& term : queryTerms) {
        if (!term.empty()) {
            lowercaseTerms.push_back(lowercase(term));
        }
    }

    size_t earliestPosition = string::npos;
    size_t earliestLength = 0;
    for (const string& term : lowercaseTerms) {
        size_t position = lowercaseContent.find(term);
        while (position != string::npos) {
            const size_t end = position + term.length();
            const bool startsWord = position == 0 || !isWordCharacter(documentContent[position - 1]);
            const bool endsWord = end == documentContent.length() || !isWordCharacter(documentContent[end]);
            if (startsWord && endsWord) {
                if (position < earliestPosition) {
                    earliestPosition = position;
                    earliestLength = term.length();
                }
                break;
            }
            position = lowercaseContent.find(term, position + 1);
        }
    }

    if (earliestPosition == string::npos) {
        return {};
    }

    const size_t matchEnd = earliestPosition + earliestLength;
    const size_t start = earliestPosition > 50 ? earliestPosition - 50 : 0;
    const size_t end = matchEnd + min(size_t{50}, documentContent.length() - matchEnd);

    string snippet;
    if (start > 0) snippet += "...";
    size_t position = start;
    while (position < end) {
        size_t matchedLength = 0;
        for (const string& term : lowercaseTerms) {
            if (term.length() <= matchedLength || position + term.length() > end) continue;
            if (lowercaseContent.compare(position, term.length(), term) != 0) continue;

            const size_t termEnd = position + term.length();
            const bool startsWord = position == 0 || !isWordCharacter(documentContent[position - 1]);
            const bool endsWord = termEnd == documentContent.length() || !isWordCharacter(documentContent[termEnd]);
            if (startsWord && endsWord) matchedLength = term.length();
        }

        if (matchedLength > 0) {
            snippet += "\033[1;31m";
            snippet.append(documentContent, position, matchedLength);
            snippet += "\033[0m";
            position += matchedLength;
        } else {
            snippet += documentContent[position++];
        }
    }
    if (end < documentContent.length()) snippet += "...";
    return snippet;
}
