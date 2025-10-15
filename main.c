#include <stdio.h>
#include <stdlib.h>

#define MAX_ROW 15
#define MAX_COLUMN 15
#define WINNING_CONDITION 5
#define FILENAME_LENGTH 50
#define PLAYER1 'X'
#define PLAYER2 'O'

// Function prototypes
void printGrid(int row, int column, char** board);
int defensive1(char player, int row, int column, char** board);
int defensive2(char player, int row, int column, char** board);
int defensive3(char player, int row, int column, char** board);
int offensive1(char player, int row, int column, char** board);
int offensive2(char player, int row, int column, char** board);
int offensive3(char player, int row, int column, char** board);
int checkWin(char player, int row, int column, char** board);
int checkDraw(int row, int column, char** board);
void saveBoardToFile(int row, int column, char** board, char filename[], int gameMode);
char** loadBoardFromFile(int *row, int *column, char filename[], int *gameMode);
void makeHumanMove(char player, int row, int column, char** str);
int makeComputerMove(char player, int row, int column, char** board);
char** initializeBoard(int row, int column);

void printGrid(int row, int column, char** board) {
    printf("   ");
    for (int i = 1; i <= column; i++) {
        printf("% -4d", i);
    }
    printf("\n");

    for (int i = 0; i < row; i++) {
        printf("%-4d", i + 1);
        for (int j = 0; j < column; j++) {
            printf("%-4c", board[i][j]);
        }
        printf("\n");
    }
}


// Defensive Strategy 1: Block potential threats in horizontal lines
int defensive1(char player, int row, int column, char** board) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j <= column - 4; j++) {
            if (board[i][j] == PLAYER2 && board[i][j + 1] == PLAYER2 && board[i][j + 2] == PLAYER2 &&
                board[i][j + 3] == '-') {
                if (i == row - 1 || board[i + 1][j + 3] != '-') {
                    return (i + 1) * column + j + 3;
                }
            }
        }
    }
    return -1; // No immediate threat to block
}

// Defensive Strategy 2: Block potential threats in vertical lines
int defensive2(char player, int row, int column, char** board) {
    for (int j = 0; j < column; j++) {
        for (int i = 0; i <= row - 4; i++) {
            if (board[i][j] == PLAYER2 && board[i + 1][j] == PLAYER2 && board[i + 2][j] == PLAYER2 &&
                board[i + 3][j] == '-') {
                if (i == 0 || board[i - 1][j] != '-') {
                    return (i) * column + j;
                }
            }
        }
    }
    return -1; // No immediate threat to block
}

// Defensive Strategy 3: Block potential threats in diagonal (top-left to bottom-right) lines
int defensive3(char player, int row, int column, char** board) {
    for (int i = 0; i <= row - 4; i++) {
        for (int j = 0; j <= column - 4; j++) {
            if (board[i][j] == PLAYER2 && board[i + 1][j + 1] == PLAYER2 && board[i + 2][j + 2] == PLAYER2 &&
                board[i + 3][j + 3] == '-') {
                if (i == 0 || j == 0 || board[i - 1][j - 1] != '-') {
                    return (i) * column + j;
                }
            }
        }
    }
    return -1; // No immediate threat to block
}


// Offensive Strategy 1: Create winning combinations in horizontal lines
int offensive1(char player, int row, int column, char** board) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j <= column - 4; j++) {
            if (board[i][j] == player && board[i][j + 1] == player && board[i][j + 2] == player &&
                board[i][j + 3] == '-') {
                if (i == row - 1 || board[i + 1][j + 3] != '-') {
                    return (i + 1) * column + j + 3;
                }
            }
        }
    }
    return -1; // No opportunity to create a winning combination
}


// Offensive Strategy 2: Create winning combinations in vertical lines
int offensive2(char player, int row, int column, char** board) {
    for (int j = 0; j < column; j++) {
        for (int i = 0; i <= row - 4; i++) {
            if (board[i][j] == player && board[i + 1][j] == player && board[i + 2][j] == player &&
                board[i + 3][j] == '-') {
                if (i == 0 || board[i - 1][j] != '-') {
                    return (i) * column + j;
                }
            }
        }
    }
    return -1; // No opportunity to create a winning combination
}

// Offensive Strategy 3: Create winning combinations in diagonal (top-left to bottom-right) lines
int offensive3(char player, int row, int column, char** board) {
    for (int i = 0; i <= row - 4; i++) {
        for (int j = 0; j <= column - 4; j++) {
            if (board[i][j] == player && board[i + 1][j + 1] == player && board[i + 2][j + 2] == player &&
                board[i + 3][j + 3] == '-') {
                if (i == 0 || j == 0 || board[i - 1][j - 1] != '-') {
                    return (i) * column + j;
                }
            }
        }
    }
    return -1; // No opportunity to create a winning combination
}

int checkWin(char player, int row, int column, char** board) {
    // Horizontal check
    for (int i = 0; i < row; i++) {
        for (int j = 0; j <= column - 5; j++) {
            if (board[i][j] == player && board[i][j+1] == player && board[i][j+2] == player &&
                board[i][j+3] == player && board[i][j+4] == player) {
                return 1;
            }
        }
    }

    // Vertical check
    for (int i = 0; i <= row - 5; i++) {
        for (int j = 0; j < column; j++) {
            if (board[i][j] == player && board[i+1][j] == player && board[i+2][j] == player &&
                board[i+3][j] == player && board[i+4][j] == player) {
                return 1;
            }
        }
    }

    // Diagonal (top-left to bottom-right) check
    for (int i = 0; i <= row - 5; i++) {
        for (int j = 0; j <= column - 5; j++) {
            if (board[i][j] == player && board[i+1][j+1] == player && board[i+2][j+2] == player &&
                board[i+3][j+3] == player && board[i+4][j+4] == player) {
                return 1;
            }
        }
    }

    // Diagonal (top-right to bottom-left) check
    for (int i = 0; i <= row - 5; i++) {
        for (int j = 4; j < column; j++) {
            if (board[i][j] == player && board[i+1][j-1] == player && board[i+2][j-2] == player &&
                board[i+3][j-3] == player && board[i+4][j-4] == player) {
                return 1;
            }
        }
    }

    return 0; // No win
}

int checkDraw(int row, int column, char** board) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            if (board[i][j] == '-') {
                return 0; // Found an empty space, so it's not a draw
            }
        }
    }
    // No empty spaces found, check if there's a win
    if (checkWin(PLAYER1, row, column, board) || checkWin(PLAYER2, row, column, board)) {
        return 0; // There's a win, so it's not a draw
    }
    // No empty spaces and no win, it's a draw
    printf("It's a draw!\n");
    return 1;
}

void saveBoardToFile(int row, int column, char** board, char filename[], int gameMode) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    // Save the game mode, dimensions of the board
    fprintf(file, "%d %d %d\n", gameMode, row, column);

    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            fprintf(file, "%c", board[i][j]);  // Changed 'str' to 'board'
        }
        fprintf(file, "\n");
    }

    fclose(file);
    printf("Game saved to %s.\n", filename);
}

void makeHumanMove(char player, int row, int column, char** board) {
    int x, y;
    while (1) {
        printf("Enter row: ");
        scanf("%d", &x);
        printf("Enter column: ");
        scanf("%d", &y);

        x--; // Adjust for 0-based indexing
        y--; // Adjust for 0-based indexing

        if (x >= 0 && x < row && y >= 0 && y < column && board[x][y] == '-') {
            board[x][y] = player; // Place the player's symbol
            break; // Valid move, exit the loop
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

int makeComputerMove(char player, int row, int column, char** board) {
    // Defensive strategies
    int defensiveMove;

    defensiveMove = defensive1(player, row, column, board);
    if (defensiveMove != -1) {
        return defensiveMove;
    }

    defensiveMove = defensive2(player, row, column, board);
    if (defensiveMove != -1) {
        return defensiveMove;
    }

    defensiveMove = defensive3(player, row, column, board);
    if (defensiveMove != -1) {
        return defensiveMove;
    }

    // Offensive strategies
    int offensiveMove;

    offensiveMove = offensive1(player, row, column, board);
    if (offensiveMove != -1) {
        return offensiveMove;
    }

    offensiveMove = offensive2(player, row, column, board);
    if (offensiveMove != -1) {
        return offensiveMove;
    }

    offensiveMove = offensive3(player, row, column, board);
    if (offensiveMove != -1) {
        return offensiveMove;
    }

    // If no specific strategy is applicable, generate a random move
    int availableMoves[column];
    int numAvailableMoves = 0;

    for (int i = 0; i < column; i++) {
        if (board[0][i] == '-') {
            availableMoves[numAvailableMoves++] = i;
        }
    }

    if (numAvailableMoves > 0) {
        int randomIndex = rand() % numAvailableMoves;
        int selectedColumn = availableMoves[randomIndex];

        for (int i = row - 1; i >= 0; i--) {
            if (board[i][selectedColumn] == '-') {
                board[i][selectedColumn] = player;
                return i * column + selectedColumn; // Return the move position
            }
        }
    }

    return -1; // No move found (board is full or an error occurred)
}

char** loadBoardFromFile(int *row, int *column, char filename[], int *gameMode) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file '%s' for reading.\n", filename);
        return NULL;
    }

    int newRow, newColumn, newGameMode;
    if (fscanf(file, "%d %d %d\n", &newGameMode, &newRow, &newColumn) != 3) {
        printf("Invalid file format. Could not read game mode and dimensions.\n");
        fclose(file);
        return NULL;
    }

    char** newBoard = (char**)malloc(newRow * sizeof(char*));
    if (newBoard == NULL) {
        printf("Error: Memory allocation failed for new board.\n");
        fclose(file);
        return NULL;
    }

    for (int i = 0; i < newRow; i++) {
        newBoard[i] = (char*)malloc(newColumn * sizeof(char));
        if (newBoard[i] == NULL) {
            printf("Error: Memory allocation failed for row %d.\n", i);
            for (int j = 0; j < i; j++) {
                free(newBoard[j]);
            }
            free(newBoard);
            fclose(file);
            return NULL;
        }

        for (int j = 0; j < newColumn; j++) {
            int c = fgetc(file);
            if (c == '\n') { // Skip newline characters
                j--;
                continue;
            }
            newBoard[i][j] = (char)c;
        }
    }

    fclose(file);
    printf("Game loaded from '%s'.\n", filename);

    *row = newRow;
    *column = newColumn;
    *gameMode = newGameMode; // Set the game mode
    return newBoard;
}

char** initializeBoard(int row, int column) {
    char** board = (char**)malloc(row * sizeof(char*));
    for (int i = 0; i < row; i++) {
        board[i] = (char*)malloc(column * sizeof(char));
        // Initialize the board with '-' characters
        for (int j = 0; j < column; j++) {
            board[i][j] = '-';
        }}
    return board;
}

int main() {
    int boardSizeRow, boardSizeColumn;
    char currentPlayer = PLAYER1;
    int gameOver = 0;
    char saveFilename[FILENAME_LENGTH];
    char loadFilename[FILENAME_LENGTH];
    int gameMode;

    // Ask for the game mode
    printf("Choose the game mode:\n");
    printf("1. 1 player\n");
    printf("2. 2 players\n");
    printf("Enter your choice: ");
    scanf("%d", &gameMode);

    if (gameMode != 1 && gameMode != 2) {
        printf("Invalid game mode choice.\n");
        return 1;
    }

    // Ask for the number of rows and columns
    printf("Enter the number of rows (between 10 and 15): ");
    scanf("%d", &boardSizeRow);
    if (boardSizeRow < 10 || boardSizeRow > 15) {
        printf("Invalid number of rows. The number of rows must be between 10 and 15.\n");
        return 1;
    }

    printf("Enter the number of columns (between 10 and 15): ");
    scanf("%d", &boardSizeColumn);
    if (boardSizeColumn < 10 || boardSizeColumn > 15) {
        printf("Invalid number of columns. The number of columns must be between 10 and 15.\n");
        return 1;
    }

    // Initialize the game board
    char** board = initializeBoard(boardSizeRow, boardSizeColumn);

    // Main game loop
    while (!gameOver) {
        // Display the current state of the board
        printGrid(boardSizeRow, boardSizeColumn, board);

        // Display menu options
        printf("Menu:\n");
        printf("1. Continue\n");
        printf("2. Save game to a file\n");
        printf("3. Load game from a file\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Make a move
                if (currentPlayer == PLAYER1) {
                    printf("Player 1's turn (X):\n");
                    makeHumanMove(PLAYER1, boardSizeRow, boardSizeColumn, board);
                } else {
                    if (gameMode == 2) {
                        printf("Player 2's turn (O):\n");
                        makeHumanMove(PLAYER2, boardSizeRow, boardSizeColumn, board);
                    } else {
                        printf("Computer's turn (O):\n");
                        makeComputerMove(PLAYER2, boardSizeRow, boardSizeColumn, board);
                    }
                }

                // Check for a win
                if (checkWin(currentPlayer, boardSizeRow, boardSizeColumn, board)) {
                    printf("Player %c wins!\n", currentPlayer);
                    gameOver = 1;
                } else if (checkDraw(boardSizeRow, boardSizeColumn, board)) {
                    // Only check for a draw if no win
                    gameOver = 1;
                } else {
                    // Switch to the other player
                    currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
                }
                break;

            case 2:
                // Save the game to a file
                printf("Enter the filename to save: ");
                scanf("%s", saveFilename);
                saveBoardToFile(boardSizeRow, boardSizeColumn, board, saveFilename, gameMode);
                break;

            case 3:
                // Load the game from a file
                printf("Enter the filename to load: ");
                scanf("%s", loadFilename);
                int newGameMode;
                char** newBoard = loadBoardFromFile(&boardSizeRow, &boardSizeColumn, loadFilename, &newGameMode);
                if (newBoard != NULL) {
                    // Free the old board
                    for (int i = 0; i < boardSizeRow; i++) {
                        free(board[i]);
                    }
                    free(board);

                    // Assign the new board
                    board = newBoard;
                    gameMode = newGameMode; // Update the game mode
                }
                break;

            case 4:
                // Exit the game
                gameOver = 1;
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    // Free the board memory
    for (int i = 0; i < boardSizeRow; i++) {
        free(board[i]);
    }
    free(board);

    return 0;
}
