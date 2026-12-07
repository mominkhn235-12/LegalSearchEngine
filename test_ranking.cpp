#include "src/RankingModule.h"

#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

int main() {
    const RankingModule rankingModule;

    const std::unordered_map<std::string, std::vector<std::pair<int, int>>> differentScores = {
        {"term", {{1, 2}, {2, 3}, {3, 1}}}
    };
    const auto differentScoresRanking = rankingModule.rank(differentScores);

    std::cout << "Test 1 - Different scores:\n";
    for (std::size_t i = 0; i < differentScoresRanking.size(); ++i) {
        std::cout << i + 1 << ". Document " << differentScoresRanking[i].first
                  << " - Score " << differentScoresRanking[i].second << '\n';
    }

    const std::unordered_map<std::string, std::vector<std::pair<int, int>>> equalScores = {
        {"term", {{3, 1}, {1, 1}, {2, 1}}}
    };
    const auto equalScoresRanking = rankingModule.rank(equalScores);

    std::cout << "\nTest 2 - Equal scores:\n";
    for (std::size_t i = 0; i < equalScoresRanking.size(); ++i) {
        std::cout << i + 1 << ". Document " << equalScoresRanking[i].first
                  << " - Score " << equalScoresRanking[i].second << '\n';
    }

    return 0;
}
