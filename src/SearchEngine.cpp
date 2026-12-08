#include "SearchEngine.h"

#include <algorithm>
#include <unordered_set>
#include <utility>

namespace {
// SnippetGenerator adds ANSI color for terminal output. Remove CSI sequences
// here so callers receive plain text suitable for JSON and browser rendering.
std::string stripAnsiSequences(const std::string& text) {
    std::string plain;
    plain.reserve(text.size());

    for (std::size_t i = 0; i < text.size();) {
        if (static_cast<unsigned char>(text[i]) == 0x1B && i + 1 < text.size() && text[i + 1] == '[') {
            i += 2;
            while (i < text.size()) {
                const unsigned char character = static_cast<unsigned char>(text[i++]);
                if (character >= 0x40 && character <= 0x7E) {
                    break;
                }
            }
            continue;
        }
        plain.push_back(text[i++]);
    }
    return plain;
}
} // namespace

SearchEngine::SearchEngine(const std::string& dataFolder)
    : queryProcessor_(textProcessor_),
      searchModule_(indexBuilder_.getIndex()) {
    documents_ = loader_.loadDocuments(dataFolder);

    for (const Document& document : documents_) {
        documentsById_.emplace(document.id, &document);
        const std::vector<std::string> words = textProcessor_.process(document.content);
        indexBuilder_.addDocument(document.id, words);
    }

    for (const auto& term : indexBuilder_.getIndex()) {
        autocomplete_.insert(term.first);
    }
}

std::vector<SearchResult> SearchEngine::search(const std::string& query) const {
    const std::vector<std::string> queryWords = queryProcessor_.process(query);
    if (queryWords.empty() || documents_.empty()) {
        return {};
    }

    // Match the CLI behavior: each distinct processed term is searched once;
    // RankingModule unions matches and adds their term frequencies.
    std::unordered_map<std::string, std::vector<std::pair<int, int>>> termResults;
    for (const std::string& word : queryWords) {
        termResults.emplace(word, searchModule_.search(word));
    }

    const std::vector<std::pair<int, int>> ranked = rankingModule_.rank(termResults);
    std::vector<SearchResult> results;
    results.reserve(ranked.size());
    for (const auto& match : ranked) {
        const auto document = documentsById_.find(match.first);
        if (document == documentsById_.end()) {
            continue;
        }

        const std::string snippet = snippetGenerator_.generate(
            document->second->content, queryWords);
        results.push_back({match.first, document->second->filename,
                           match.second, stripAnsiSequences(snippet)});
    }
    return results;
}

std::vector<std::string> SearchEngine::suggest(const std::string& prefix,
                                               std::size_t limit) const {
    if (limit == 0 || prefix.empty()) {
        return {};
    }

    const std::vector<std::string> words = queryProcessor_.process(prefix);
    if (words.empty()) {
        return {};
    }

    std::vector<std::string> suggestions = autocomplete_.suggest(words.back());
    std::sort(suggestions.begin(), suggestions.end());
    suggestions.erase(std::unique(suggestions.begin(), suggestions.end()), suggestions.end());
    if (suggestions.size() > limit) {
        suggestions.resize(limit);
    }
    return suggestions;
}

bool SearchEngine::isReady() const noexcept {
    return !documents_.empty() && !indexBuilder_.getIndex().empty();
}

std::size_t SearchEngine::documentCount() const noexcept {
    return documents_.size();
}
