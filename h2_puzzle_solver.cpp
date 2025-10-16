/**
 * @file h2_ puzzle_solver.cpp
 * @brief 4x4 Sliding Puzzle Solver using BFS (Breadth-First Search)
 * 
 * This program solves the 4x4 sliding puzzle by finding the minimum number
 * of moves required to reach the goal state from the initial state.
 * 
 * Goal state: "ABCDEFGHIJKLMNO#"
 * Where '#' represents the empty space.
 * 
 * @author JAPeTo
 * @version 1.6
 */
#include <iostream>
#include <queue>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <string>

using namespace std;

const string TARGET = "ABCDEFGHIJKLMNO#";

static inline int h2(const string &s){
    int sum = 0;
    for (int i = 0; i < 16; ++i){
        char ch = s[i];
        if (ch == '#') continue;
        int goal = ch - 'A';
        int r1 = i / 4, c1 = i % 4;
        int r2 = goal / 4, c2 = goal % 4;
        sum += abs(r1 - r2) + abs(c1 - c2);
    }
    return sum;
}

int aStarSearch(string start){
    if (start == TARGET) return 0;

    struct Node { int f, g; string s; };
    struct Cmp { bool operator()(const Node& a, const Node& b) const { return a.f > b.f; } };

    priority_queue<Node, vector<Node>, Cmp> pq;
    unordered_map<string,int> gscore;

    gscore[start] = 0;
    pq.push({h2(start), 0, start});

    while (!pq.empty()){
        Node cur = pq.top(); pq.pop();
        const string &s = cur.s;
        int g = cur.g;

        if (s == TARGET) return g;
        if (g > gscore[s]) continue;

        int pos = s.find('#');
        int r = pos / 4, c = pos % 4;

        auto try_move = [&](int nr, int nc){
            if (nr < 0 || nr >= 4 || nc < 0 || nc >= 4) return;
            int npos = nr * 4 + nc;
            string ns = s;
            swap(ns[pos], ns[npos]);
            int ng = g + 1;
            auto it = gscore.find(ns);
            if (it == gscore.end() || ng < it->second){
                gscore[ns] = ng;
                pq.push({ng + h2(ns), ng, ns});
            }
        };

        try_move(r-1, c);
        try_move(r+1, c);
        try_move(r, c-1);
        try_move(r, c+1);
    }
    return -1;
}

int main(){
      string start;
      cin >> start;
      int result = aStarSearch(start);
      cout << result << endl;
      return 0;
}
