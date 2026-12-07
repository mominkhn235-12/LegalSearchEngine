#include "Autocomplete.h"

using namespace std;

namespace {
void destroyTrie(TrieNode* node) {
    if (node == nullptr) {
        return;
    }

    for (const auto& child : node->children) {
        destroyTrie(child.second);
    }

    delete node;
}
} // namespace

Autocomplete::Autocomplete()
    : root(new TrieNode()) {}

Autocomplete::~Autocomplete() {
    destroyTrie(root);
}

void Autocomplete::insert(const string& word) {
   
    if (word.empty()) {
    return;
}
 TrieNode* current = root;

    for (char character : word) {
        auto child = current->children.find(character);
        if (child == current->children.end()) {
            TrieNode* newNode = new TrieNode();
            child = current->children.emplace(character, newNode).first;
        }
        current = child->second;
    }

    current->isEndOfWord = true;
}

bool Autocomplete::contains(const string& word) const {
    if (word.empty()) {
        return false;
    }

    const TrieNode* current = root;
    for (char character : word) {
        auto child = current->children.find(character);
        if (child == current->children.end()) {
            return false;
        }
        current = child->second;
    }

    return current->isEndOfWord;
}

void Autocomplete::collectSuggestions(
    const TrieNode* node,
    string& currentWord,
    vector<string>& suggestions) const {
    if (node->isEndOfWord) {
        suggestions.push_back(currentWord);
    }

    for (const auto& child : node->children) {
        currentWord.push_back(child.first);
        collectSuggestions(child.second, currentWord, suggestions);
        currentWord.pop_back();
    }
}

vector<string> Autocomplete::suggest(const string& prefix) const {
    vector<string> suggestions;
    if (prefix.empty()) {
        string currentWord;
        collectSuggestions(root, currentWord, suggestions);
        return suggestions;
    }

    const TrieNode* current = root;
    for (char character : prefix) {
        auto child = current->children.find(character);
        if (child == current->children.end()) {
            return {};
        }
        current = child->second;
    }

    string currentWord = prefix;
    collectSuggestions(current, currentWord, suggestions);
    return suggestions;
}
