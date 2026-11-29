#include <bits/stdc++.h>
using namespace std;

pair<bool, vector<int>> removeCoins(int n, vector<char>& coins) {
    pair<bool, vector<int>> p;
    int countH = 0;

    for (char c : coins) {
        if (c == 'H') {
            countH++;
        }
    }

    if (countH % 2 == 1) {
        p.first = true;
    } else {
        p.first = false;
        return p;
    }

    int ptr = 0;
    while (ptr < n) {
        if (coins[ptr] == 'H') {
            coins[ptr] = '_';
            p.second.push_back(ptr);

            if (ptr + 1 < n && coins[ptr + 1] != '_') {
                coins[ptr + 1] = (coins[ptr + 1] == 'H') ? 'T' : 'H';
            }

            if (ptr - 1 >= 0 && coins[ptr - 1] != '_') {
                coins[ptr - 1] = (coins[ptr - 1] == 'H') ? 'T' : 'H';
                ptr--;
            } else {
                ptr++;
            }
        } else {
            ptr++;
        }
    }

    return p;
}


int main() {
    int t;
    cin>>t;

    while(t--)
    {
        int n;
        vector<char> coins;
        pair<bool,vector<int>> result;

        cin>>n;
        for(int i=0;i<n;i++)
        {
            char x;
            cin >> x;
            coins.push_back(x);
        }

        result=removeCoins(n,coins);

        if (result.first == true) {
            cout << "Coin Removal is possible\n";
            for (int idx : result.second) { // Changed char -> int
                cout << idx << " ";
            }
            cout << "\n"; // Added newline
        } 
        else {
            cout << "Coin Removal is impossible\n"; // Added newline
        }


    }

   
}