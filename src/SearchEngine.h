#pragma once

#include "Autocomplete.h"
#include "DocumentLoader.h"
#include "IndexBuilder.h"
#include "QueryProcessor.h"
#include "RankingModule.h"
#include "SearchModule.h"
#include "SnippetGenerator.h"
#include "TextProcessor.h"

#include <string>
#include <unordered_map>
#include <vector>

struct SearchResult {
    int documentId;
    std::string filename;
    int relevanceScore;
    std::string snippet;
};

// Owns the loaded documents and the existing indexing/search components.
class SearchEngine {
public:
    explicit SearchEngine(const std::string& dataFolder = "data");

    // Returns OR-style matches ranked by summed term frequency. Empty/stop-word
    // only queries return an empty result list.
    std::vector<SearchResult> search(const std::string& query) const;

    // Suggests indexed words for the final query token, in alphabetical order.
    std::vector<std::string> suggest(const std::string& prefix,
                                     std::size_t limit = 8) const;

    bool isReady() const noexcept;
    std::size_t documentCount() const noexcept;

private:
    DocumentLoader loader_;
    Autocomplete autocomplete_;
    TextProcessor textProcessor_;
    QueryProcessor queryProcessor_;
    IndexBuilder indexBuilder_;
    SearchModule searchModule_;
    RankingModule rankingModule_;
    SnippetGenerator snippetGenerator_;
    std::vector<Document> documents_;
    std::unordered_map<int, const Document*> documentsById_;
};
