#include "src/Autocomplete.h"
#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    Autocomplete autocomplete;

    autocomplete.insert("court");
    autocomplete.insert("courthouse");
    autocomplete.insert("courtyard");
    autocomplete.insert("county");
    autocomplete.insert("murder");

    vector<string> results = autocomplete.suggest("court");

    cout << "Suggestions:\n";

    for (const string& word : results) {
        cout << word << '\n';
    }

    return 0;
}