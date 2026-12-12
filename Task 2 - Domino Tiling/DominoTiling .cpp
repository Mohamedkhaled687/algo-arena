
#include <iostream>
#include <vector>
#include <utility>
using namespace std;
//0 -> Empty Square
//1 -> Covered Square
//2 -> Missing Square


//custom datatype to represent the domain as ot consists of 2 coordinates each pair represented by (row,column)
struct Domino {
    pair<int, int> first;
    pair<int, int> second;
};

//the recursive function
//we take reference of the vectors to make changes directly on it instead of filling the memory with copies
//takes a reference of the 2D vector that stores the chessBoard
//takes a reference of the stored domino placement on the board (those are the already placed dominoes)
//the function returns boolean cause we are only concerned about rather there is a solution or not no concerns about the placements as long as the Missing squares are empty
bool solve(vector<vector<int>>& board,
           int n,
           vector<Domino>& dominoes) {

    // Find the first empty square
    // r >> row , c >> columns
    //both initialized by -1 as a special value that represents that we haven't found an empty square yet (since we already use 0,1,2)
    int r = -1, c = -1;
    //outer loop : loops on rows
    for (int i = 0; i < n && r == -1; i++) {
        //inner loop : loops on columns
        for (int j = 0; j < n; j++) {
            //we are aiming to find a place on the board that has a value of 0 that represents that this cell is empty so we can start placement form it
            //we choose the first empty cell we have found to reduce the number of probabilities we're trying out
            if (board[i][j] == 0) {
                r = i;
                c = j;
                //leave loop since we found what we were looking for "an empty cell"
                break;
            }
        }
    }

    // All squares are covered
    //the recursion base case
    //the board is fully placed
    if (r == -1)
        //true represents a valid tiling
        return true;

    // Try Horizontal placement (right)
    //first condition "c + 1 < n" used to make sure that we are within the board borders
    //second condition "board[r][c + 1] == 0" checks that the cell on the right is empty
    if (c + 1 < n && board[r][c + 1] == 0) {

        //change the coordinates state from empty to covered
        board[r][c] = 1;
        board[r][c + 1] = 1;

        //save the new domino place in the end of the vector
        // we have a domino placed on (r,c) (r,c+1) saved on the vector
        dominoes.push_back({{r, c}, {r, c + 1}});

        //recursive call
        //we call same function again with the new board and domino placement
        if (solve(board, n, dominoes))
            //returns true if solution found
            return true;

        // Backtrack
        //we go here only if the recursive call return false "a dead end" we can't fully fill up the entire board it may be because of bad placement or that it's possible to fill it
        //remove last placement from the saved placed dominoes
        dominoes.pop_back();
        //return the coordinates of these two pairs to 0 to represent that they're empty again
        board[r][c] = 0;
        board[r][c + 1] = 0;
    }

    // Try Vertical placement (down)
    //first condition "r + 1 < n" used to make sure that we are within the board borders
    //second condition "board[r + 1][c] == 0" checks that the cell beneath is empty
    if (r + 1 < n && board[r + 1][c] == 0) {

        //change the cordinates state from empty to covered
        board[r][c] = 1;
        board[r + 1][c] = 1;

        //save the new domino place in the end of the vector
        // we have a domino placed on (r,c) (r+1,c) saved on the vector
        dominoes.push_back({{r, c}, {r + 1, c}});

        //recursive call
        //we call same function again with the new board and domino placement
        if (solve(board, n, dominoes))
            return true;

        // Backtrack
        //remove last placement from the saved placed dominoes
        dominoes.pop_back();
        board[r][c] = 0;
        board[r + 1][c] = 0;
    }

    //no possible placement
    //return false to the previous call so it perform the backtracking in response
    return false;
}

// Main required function
//here we are connecting the algorithm with outer world, preparing the board, make sure of valid inputs only and show results
//returns whether can we perform the tiling or not and the coordinates where dominoes are saved by returning the dominoes vector
pair<bool, vector<Domino>> tileDominoes(
    int n,
    pair<int, int> missing1,
    pair<int, int> missing2
) {
    //creates the dominoes vector that will store all valid placed dominoes we will pass it to the solve() function that will store dominoes on it
    vector<Domino> dominoes;

    //make sure that only valid sizes are accepted
    if (n < 2 || n > 8)
        return {false, {}};

    //extract the coordinates of the 2 missing cells
    int r1 = missing1.first;
    int c1 = missing1.second;
    int r2 = missing2.first;
    int c2 = missing2.second;

    // Validate coordinates
    if (r1 < 0 || r1 >= n || c1 < 0 || c1 >= n ||
        r2 < 0 || r2 >= n || c2 < 0 || c2 >= n)
        return {false, {}};

    // Missing squares must be different
    if (missing1 == missing2)
        return {false, {}};

    // Validate opposite colors
    //(row + column) % 2 should give 2 different number
    if ((r1 + c1) % 2 == (r2 + c2) % 2)
        return {false, {}};

    // 0 = Empty, 1 = Covered, 2 = Missing
    //whole board initialized with 0
    vector<vector<int>> board(n, vector<int>(n, 0));

    //to mark missing squares
    board[r1][c1] = 2;
    board[r2][c2] = 2;

    //calling the algorithm
    bool possible = solve(board, n, dominoes);

    //clear the dominoes if no solution exists so the user won't get some randomized placements
    if (!possible)
        dominoes.clear();

    return {possible, dominoes};
}


