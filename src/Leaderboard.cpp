#include "Leaderboard.hpp"
#include <algorithm>
#include <fstream>

bool compare_scores(ScoreEntry const &a, ScoreEntry const &b)
{
    return a.score > b.score;
}

std::vector<ScoreEntry> load_scores()
{
    std::vector<ScoreEntry> scores{};
    std::ifstream file{"scores.txt"};
    ScoreEntry entry{};

    while (file >> entry.name >> entry.score)
    {
        scores.push_back(entry);
    }

    std::sort(scores.begin(), scores.end(), compare_scores);

    if (scores.size() > 10)
    {
        scores.resize(10);
    }

    return scores;
}

bool is_top_10(std::vector<ScoreEntry> const &scores, int score)
{
    if (score <= 0)
    {
        return false;
    }
    if (scores.size() < 10)
    {
        return true;
    }
    return score > scores.back().score;
}

void add_score(std::string const &name, int score)
{
    std::vector<ScoreEntry> scores{load_scores()};
    scores.push_back({name, score});

    std::sort(scores.begin(), scores.end(), compare_scores);
    if (scores.size() > 10)
    {
        scores.resize(10);
    }

    std::ofstream file{"scores.txt"};
    for (ScoreEntry const &entry : scores)
    {
        file << entry.name << ' ' << entry.score << '\n';
    }
}
