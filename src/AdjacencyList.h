#pragma once

#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

class AdjacencyList {
private:
    unordered_map<string, int> urlMap;
    vector<string> urlList;
    vector<vector<int>> inLinks;
    vector<int> outDeg;

    int addUrl(const string &u);

public:
    // adds an edge from src to dst. Ignores self-links (like src == dst).
    void addEdge(const string &src, const string &dst);
    void ParseInput(const string &inp);
    string PageRank(int numIterations);
};
