#include <iostream>
#include <string>
#include <array>
#include <algorithm> // for transform
#include <cctype>    // for .tolower()  
#include <regex>

using namespace std;
using Board = array<array<char,3>,3>;


string toLowerCase(string str);

void initializePlayed(Board &board);
void wantToPlayGame();
void showGame();
void showGame(Board board);
void userPlay(Board &board, char turn);
bool isPositionValid(Board board, string input);
bool checkResult(Board board, size_t &i);

string wrongInput = "(Wrong Input!)\n";


int main(){
    Board board;
    bool continueGame = true;
    char turn;
 
    wantToPlayGame();
    
    initializePlayed(board);
    showGame(board);

    size_t i;
    for (i = 0; continueGame; i++) {
        turn = i % 2 == 0 ? 'X' : 'O';
        userPlay(board, turn);
        showGame(board);
        continueGame = checkResult(board,  i);
    }

    if (i > 9) {
        cout << "Game ended in a draw! Better luck next time!\n";
    }
    else {
        cout << "Player using " << turn << " won the game! Nicely Done!\n";
    }
    
    return 0;
}

void initializePlayed(Board &board) {
    for (size_t i = 0; i < board.size(); i++) {
        for (size_t j = 0; j < board[i].size(); j++) {
            board[i][j] = ' ';
        }        
    }
}

void wantToPlayGame() {
    string input;
    cout << "Do you want to play tic-tac-toe? [Y/N]: ";
    cin >> input;

    toLowerCase(input);

    while(input != "n" && input != "no" && input != "y" && input != "yes") {
        input = "";
        cout << wrongInput << "Do you want to play tic-tac-toe? [Y/N]: ";
        cin >> input;

        toLowerCase(input);
    }

    if (input == "n" || input == "no" ) {
        cout << "See you next time!";
        exit(0);
    }
    cout << "To play put set coordinates then where you want to play, X starts!\nExample: '1,1' and X will be put in the position (1,1).\n\n";
    
}

void showGame(Board board) {
    string str = (string)"\033[4m\n" + // '\033[4m' makes text underlined
                "  1 | 2 | 3 \n"
                "1 " + board[0][0] + " | " + board[0][1] + " | " + board[0][2] + " \n" +
                "2 " + board[1][0] + " | " + board[1][1] + " | " + board[1][2] + " \n" + "\033[0m" // '\033[0m' removes text formating, such as underlining
                "3 " + board[2][0] + " | " + board[2][1] + " | " + board[2][2] + " \n\n";
    
    cout << str;
}

void showGame() {
    cout << "\n\nNo game yet:(\n\n";
}

void userPlay(Board &board, char turn) {
    regex pattern(R"([1-3],[1-3])");
    string input = "";

    cout << "'" << turn << "' to play, in what coordinates do you want to play? (1-3,1-3): ";
    cin >> input;
    
    while (!regex_match(input, pattern) || (regex_match(input, pattern) && !isPositionValid(board, input) ) ) {
        cout << wrongInput;
        cout << "'" << turn << "' to play, in what coordinates do you want to play? (1-3,1-3): ";
        cin >> input;
    }

    size_t x = (input[0] - '0') - 1;
    size_t y = (input[2] - '0') - 1;
    board[x][y] = turn;
}

bool isPositionValid(Board board, string input) {       
    size_t x = (input[0] - '0') - 1;
    size_t y = (input[2] - '0') - 1;
    return board[x][y] == ' ';
}

bool checkResult(Board board, size_t &numberOfMoves) {
    for (size_t i = 0; i < 3; i++) {
        if( (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][0] == board[i][2]) ||
            (board[0][i] != ' ' && board[0][i] == board[1][i] && board[0][i] == board[2][i]) ) {
            return false;
        }
    }
    if(board[1][1] != ' ' && ((board[1][1] == board[0][0] && board[1][1] == board[2][2]) ||
                              (board[1][1] == board[2][0] && board[1][1] == board[0][2]) )) {
        return false;
    }

    if(numberOfMoves >= 8) {
        numberOfMoves++;
        return false;
    }

    return true;    
}

string toLowerCase(string str) {
    transform(str.begin(), str.end(), str.begin(), [](unsigned char c){ return std::tolower(c); });
    return str;
}