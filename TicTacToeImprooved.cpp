#include <iostream>
#include <ctime>

void notationPrintBoard (int board[3][3]) {
    std::cout << " "<< board[0][0] <<" | "<< board[0][1] <<" | "<< board[0][2] <<" " << '\n';
    std::cout << "___|___|___" << '\n';
    std::cout << " "<< board[1][0] <<" | "<< board[1][1] <<" | "<< board[1][2] <<" " << '\n';
    std::cout << "___|___|___" << '\n';
    std::cout << " "<< board[2][0] <<" | "<< board[2][1] <<" | "<< board[2][2] <<" " << '\n';
    std::cout << "   |   |   " << '\n' << '\n';
}

void printBoard (char board[3][3]) {
    std::cout << " "<< board[0][0] <<" | "<< board[0][1] <<" | "<< board[0][2] <<" " << '\n';
    std::cout << "___|___|___" << '\n';
    std::cout << " "<< board[1][0] <<" | "<< board[1][1] <<" | "<< board[1][2] <<" " << '\n';
    std::cout << "___|___|___" << '\n';
    std::cout << " "<< board[2][0] <<" | "<< board[2][1] <<" | "<< board[2][2] <<" " << '\n';
    std::cout << "   |   |   " << '\n' << '\n';
}

void menu () {
    std::cout << "\n";
    std::cout << "==========================================================\n";
    std::cout << "                TIC TAC TOE IMPROVED                      \n";
    std::cout << "==========================================================\n";
    std::cout << "  _____ ___  ____     _____  _    ____     _____  ___  _____\n";
    std::cout << " |_   _|_ _|/ ___|   |_   _|/ \\  / ___|   |_   _|/ _ \\| ____|\n";
    std::cout << "   | |  | || |         | | / _ \\| |         | | | | | |  _|  \n";
    std::cout << "   | |  | || |___      | |/ ___ \\ |___      | | | |_| | |___ \n";
    std::cout << "   |_| |___|\\____|     |_/_/   \\_\\____|     |_|  \\___/|_____|\n";
    std::cout << "                                                            \n";
    std::cout << "                     I M P R O V E D                        \n";
    std::cout << "==========================================================\n";
    std::cout << "\n";
}

int getPlayerChoice () {
    int position;
    int exampleBoard[3][3] = {{1,2,3},
                              {4,5,6},
                              {7,8,9}};

    notationPrintBoard(exampleBoard);

    do {
        std::cout << "Please choose a position to play" << '\n';
        std::cout << "Choice: ";
        std::cin >> position;
        std::cout << '\n';
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            position = 0;
        }
    } while (position < 1 || position > 9);
    return position;
}

bool checkMoveValidity(int move, char board[3][3]) {
    int row = (move - 1) / 3;
    int col = (move - 1) % 3;
    return board[row][col] != 'X' && board[row][col] != 'O';
}

void writeChar (int move, char board[3][3], char symbol) {
    int row = (move - 1) / 3;
    int col = (move - 1) % 3;
    board[row][col] = symbol;
}

void checkWin (char board[3][3], int moves, bool &someoneWon) {
    
    if ((board[0][0] == 'X' && board[0][1] == 'X' && board[0][2] == 'X') ||
             (board[1][0] == 'X' && board[1][1] == 'X' && board[1][2] == 'X') ||    // rows
             (board[2][0] == 'X' && board[2][1] == 'X' && board[2][2] == 'X') ||

             (board[0][0] == 'X' && board[1][0] == 'X' && board[2][0] == 'X') ||
             (board[0][1] == 'X' && board[1][1] == 'X' && board[2][1] == 'X') ||    // columns
             (board[0][2] == 'X' && board[1][2] == 'X' && board[2][2] == 'X') ||

             (board[0][0] == 'X' && board[1][1] == 'X' && board[2][2] == 'X') ||    // diagonals
             (board[0][2] == 'X' && board[1][1] == 'X' && board[2][0] == 'X')    
    ) { // Player is X and bot is O
        std::cout << "Player Won";
        someoneWon = true; 
    }
    else if ((board[0][0] == 'O' && board[0][1] == 'O' && board[0][2] == 'O') ||
             (board[1][0] == 'O' && board[1][1] == 'O' && board[1][2] == 'O') ||    // rows
             (board[2][0] == 'O' && board[2][1] == 'O' && board[2][2] == 'O') ||

             (board[0][0] == 'O' && board[1][0] == 'O' && board[2][0] == 'O') ||
             (board[0][1] == 'O' && board[1][1] == 'O' && board[2][1] == 'O') ||    // columns
             (board[0][2] == 'O' && board[1][2] == 'O' && board[2][2] == 'O') ||

             (board[0][0] == 'O' && board[1][1] == 'O' && board[2][2] == 'O') ||    // diagonals
             (board[0][2] == 'O' && board[1][1] == 'O' && board[2][0] == 'O')    
    ) { // Player is X and bot is O
        std::cout << "Bot Won";
        someoneWon = true; 
    }
    else if (moves == 9) {
        std::cout << "Its a Tie";
        someoneWon = true;
    }
}

int main () {
    char realBoard[3][3] = {{' ',' ',' '},
                            {' ',' ',' '},
                            {' ',' ',' '}};
    int playerMove;
    int botMove;
    bool valid;
    bool someoneWon = false;
    int moves = 0;

    srand(time(NULL));
    menu(); // banner
    do {
        do {
            playerMove = getPlayerChoice();
            valid = checkMoveValidity(playerMove, realBoard);
        } while (valid == false);
        
        writeChar(playerMove, realBoard, 'X');
        printBoard(realBoard);
        std::cout << "Bot move:" << '\n' << '\n';
        moves++;
        checkWin(realBoard, moves, someoneWon);
        if (someoneWon == true) break;

        do {
            botMove = rand() % 9 + 1;
            valid = checkMoveValidity(botMove, realBoard);
        } while (valid == false);
        
        writeChar(botMove, realBoard, 'O');
        printBoard(realBoard);
        moves++;
        checkWin(realBoard, moves, someoneWon);
        if (someoneWon == true) break;

    } while (someoneWon == false);
    
    return 0;
}