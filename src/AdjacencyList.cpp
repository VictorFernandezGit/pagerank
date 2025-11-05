#include "AdjacencyList.h"
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <iostream>
using namespace std;

// Just adds the URL if it's not in our map yet and returns its index
int AdjacencyList::addUrl(const string &u) {
    if (urlMap.find(u) == urlMap.end()) {
        int newIndex = urlList.size();
        urlMap[u] = newIndex;
        urlList.push_back(u);
        inLinks.push_back(vector<int>());
        outDeg.push_back(0);
        return newIndex;
    }
    return urlMap[u];
}

// Adds an edge from src to dst... if they are the same we just skip it
void AdjacencyList::addEdge(const string &src, const string &dst) {
    if (src == dst) return;
    int srcIdx = addUrl(src);
    int dstIdx = addUrl(dst);
    outDeg[srcIdx]++;
    inLinks[dstIdx].push_back(srcIdx);
}

// Parses input in the format:
//   <number_of_edges> <iterations>
void AdjacencyList::ParseInput(const string &inp) {
    istringstream iss(inp);
    int n, dummy;
    // holds the iteration value
    iss >> n >> dummy;
    string src, dst;
    for (int i = 0; i < n; i++) {
        iss >> src >> dst;
        addEdge(src, dst);
    }
}

// basic PageRank algo with a dangling node fix
// It goes through numIterations iterations, and in each round it
string AdjacencyList::PageRank(int numIterations) {
    int numPages = urlList.size();
    if (numPages == 0)
        return "";

    // start everyone off with equal ranking values
    vector<double> rank(numPages, 1.0 / numPages);
    vector<double> newRank(numPages, 0.0);

    for (int iter = 0; iter < (numIterations > 0 ? numIterations - 1 : 0); iter++) {
        double danglingSum = 0.0;

        for (int j = 0; j < numPages; j++) {
            if (outDeg[j] == 0)
                danglingSum += rank[j];
        }
        // now update each pages rank loop
        for (int i = 0; i < numPages; i++) {
            newRank[i] = 0.0;
            // Add contributions from all pages that point to i
            for (int j : inLinks[i]) {
                newRank[i] += rank[j] / outDeg[j];
            }
            // Add the even share of dangling nodes
            newRank[i] += danglingSum / numPages;
        }
        // Roll over the new rank into current rank
        rank = newRank;
    }

    // Prepare the final output - sort URLs alphabetically using vector pairs
    vector<pair<string, double>> result;
    for (int i = 0; i < numPages; i++) {
        result.push_back({ urlList[i], rank[i] });
    }
    sort(result.begin(), result.end(), [](const pair<string, double>& a, const pair<string, double>& b) {
        return a.first < b.first;
    });

    // Build the output string with two decimals
    stringstream ss;
    for (auto &entry : result) {
        ss << entry.first << " " << fixed << setprecision(2) << entry.second << "\n";
    }
    return ss.str();
}
