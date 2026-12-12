
#ifndef DOMINO_TILING_H
#define DOMINO_TILING_H

#include <vector>
#include <utility>
using namespace std;

struct Domino {
    pair<int, int> first;
    pair<int, int> second;
};

bool solve(vector<vector<int>>& board,
           int n,
           vector<Domino>& dominoes);

pair<bool, vector<Domino>> tileDominoes(
    int n,
    pair<int, int> missing1,
    pair<int, int> missing2
);

#endif

