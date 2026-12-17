#pragma once
#include <string>
#include <vector>

struct ScoreEntry
{
    std::string name{};
    int score{0};
};

std::vector<ScoreEntry> load_scores();
bool is_top_10(std::vector<ScoreEntry> const &scores, int score);
void add_score(std::string const &name, int score);
