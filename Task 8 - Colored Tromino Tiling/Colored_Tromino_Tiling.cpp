#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Tromino {
    int r[3], c[3];   // the 3 cells it covers
    char color;       // R, G or B
};

// size 2 blocks use R/G like a chessboard, all bigger blocks use B
char pickColor(int top, int left, int size) {
    if (size > 2) return 'B';
    if ((top / 2 + left / 2) % 2 == 0) return 'R';
    return 'G';
}

// (top, left) = corner of the square, (mr, mc) = its missing cell
void solve(int top, int left, int size, int mr, int mc, vector<Tromino>& tiles) {
    if (size == 1) return;

    int half = size / 2;
    int midR = top + half;
    int midC = left + half;

    // the 4 center cells, one in each quarter
    int cr[4] = {midR - 1, midR - 1, midR, midR};
    int cc[4] = {midC - 1, midC, midC - 1, midC};

    // which quarter has the missing cell (0, 1, 2 or 3)
    int missingQ = (mr >= midR) * 2 + (mc >= midC);

    // place one tromino on the center cells of the other 3 quarters
    Tromino t;
    int k = 0;
    for (int q = 0; q < 4; q++) {
        if (q != missingQ) {
            t.r[k] = cr[q];
            t.c[k] = cc[q];
            k++;
        }
    }
    t.color = pickColor(top, left, size);
    tiles.push_back(t);

    // now every quarter has one filled cell, so solve each one
    for (int q = 0; q < 4; q++) {
        int newTop = top + (q / 2) * half;
        int newLeft = left + (q % 2) * half;
        if (q == missingQ)
            solve(newTop, newLeft, half, mr, mc, tiles);
        else
            solve(newTop, newLeft, half, cr[q], cc[q], tiles);
    }
}

vector<Tromino> tileTromino(int n, int missingRow, int missingCol) {
    vector<Tromino> tiles;
    solve(0, 0, 1 << n, missingRow, missingCol, tiles);
    return tiles;
}

void printTiles(const vector<Tromino>& tiles) {
    for (int i = 0; i < (int)tiles.size(); i++) {
        cout << "Tile " << i + 1 << " (" << tiles[i].color << "): ";
        for (int j = 0; j < 3; j++)
            cout << "(" << tiles[i].r[j] << "," << tiles[i].c[j] << ") ";
        cout << endl;
    }
}

void printBoard(int size, const vector<Tromino>& tiles) {
    vector<string> board(size, string(size, 'X'));   // X = missing cell
    for (const Tromino& t : tiles)
        for (int j = 0; j < 3; j++)
            board[t.r[j]][t.c[j]] = t.color;

    cout << "\nBoard:\n";
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++)
            cout << board[i][j] << " ";
        cout << endl;
    }
}

int main() {
    int n, row, col;
    cout << "Enter n, missing row, missing column: ";
    if (!(cin >> n >> row >> col) || n < 2 || n > 10 ||
        row < 0 || col < 0 || row >= (1 << n) || col >= (1 << n)) {
        cout << "Invalid input" << endl;
        return 1;
    }

    vector<Tromino> tiles = tileTromino(n, row, col);
    cout << "\nNumber of trominoes: " << tiles.size() << endl;
    printTiles(tiles);
    printBoard(1 << n, tiles);
    return 0;
}