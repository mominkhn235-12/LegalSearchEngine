#pragma once

#include <string>
#include <unordered_map>
#include <vector>

struct TrieNode {
    std::unordered_map<char, TrieNode*> children;
    bool isEndOfWord = false;
};

class Autocomplete {
public:
    Autocomplete();
    ~Autocomplete();

    Autocomplete(const Autocomplete&) = delete;
    Autocomplete& operator=(const Autocomplete&) = delete;

    void insert(const std::string& word);
    bool contains(const std::string& word) const;
    std::vector<std::string> suggest(const std::string& prefix) const;

private:
    void collectSuggestions(
        const TrieNode* node,
        std::string& currentWord,
        std::vector<std::string>& suggestions) const;

    TrieNode* root;
};
