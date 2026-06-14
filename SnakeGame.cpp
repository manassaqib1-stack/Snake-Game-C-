#include <conio.h>
#include <iostream>
#include <windows.h>
#include <fstream>
using namespace std;

// height and width of the boundary
const int width = 75;
const int height = 25;

// Snake head coordinates of snake (x-axis, y-axis)
int x, y;
// Food coordinates
int fruitCordX, fruitCordY;
// variable to store the score of the player
int playerScore;
// Array to store the coordinates of snake tail (x-axis,
// y-axis)
int snakeTailX[100], snakeTailY[100];
// variable to store the length of the snake's tail
int snakeTailLen;
// for storing snake's moving snakesDirection
enum snakesDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
// snakesDirection variable
snakesDirection sDir;
// boolean variable for checking game is over or not
bool isGameOver;
// File path for saving the best score
const string bestScoreFile = "best_score.txt";

// Function to get the best score from the file
int GetBestScore() {
    ifstream file(bestScoreFile);
    int bestScore = 0;
    if (file.is_open()) {
        file >> bestScore;
    }
    file.close();
    return bestScore;
}

// Function to update the best score in the file
void UpdateBestScore(int newScore) {
    int bestScore = GetBestScore();
    if (newScore > bestScore) {
        ofstream file(bestScoreFile);
        if (file.is_open()) {
            file << newScore;
        }
        file.close();
    }
}

// Function to initialize game variables
void GameInit() {
    isGameOver = false;
    sDir = STOP;
    x = width / 2;
    y = height / 2;
    fruitCordX = rand() % width;
    fruitCordY = rand() % height;
    playerScore = 0;
}

#include <windows.h> // For console cursor manipulation

void GameRender(string playerName) {
    // Get the console handle
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD cursorPosition = {0, 0}; // Top-left corner

    // Reposition the cursor to the top-left corner
    SetConsoleCursorPosition(console, cursorPosition);

    // Build and display the game board
    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j <= width; j++) {
            if (j == 0 || j == width)
                cout << "#";
            else if (i == y && j == x)
                cout << "O";
            else if (i == fruitCordY && j == fruitCordX)
                cout << "*";
            else {
                bool prTail = false;
                for (int k = 0; k < snakeTailLen; k++) {
                    if (snakeTailX[k] == j && snakeTailY[k] == i) {
                        cout << "o";
                        prTail = true;
                    }
                }
                if (!prTail)
                    cout << " ";
            }
        }
        cout << endl;
    }

    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    cout << playerName << "'s Score: " << playerScore << endl;
    cout << "Best Score: " << GetBestScore() << endl;
}

// Function for updating the game state
void UpdateGame() {
    int prevX = snakeTailX[0];
    int prevY = snakeTailY[0];
    int prev2X, prev2Y;
    snakeTailX[0] = x;
    snakeTailY[0] = y;

    for (int i = 1; i < snakeTailLen; i++) {
        prev2X = snakeTailX[i];
        prev2Y = snakeTailY[i];
        snakeTailX[i] = prevX;
        snakeTailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (sDir) {
    case LEFT:
        x--;
        break;
    case RIGHT:
        x++;
        break;
    case UP:
        y--;
        break;
    case DOWN:
        y++;
        break;
    }

    // Checks for snake's collision with the wall (|) or the tail (o)
    if (x >= width || x < 0 || y >= height || y < 0)
        isGameOver = true;
    for (int i = 0; i < snakeTailLen; i++) {
        if (snakeTailX[i] == x && snakeTailY[i] == y)
            isGameOver = true;
    }

    // Checks for snake's collision with the food (*)
    if (x == fruitCordX && y == fruitCordY) {
        playerScore += 10;
        fruitCordX = rand() % width;
        fruitCordY = rand() % height;
        snakeTailLen++;
    }
}

// Function to set the game difficulty level
int SetDifficulty() {
    int dfc, choice;
    cout <<endl<< "SET DIFFICULTY"<<endl<<"1: Easy"<<endl<<"2 : Medium" << endl << "3 : Hard "
        "NOTE: if not chosen or pressed any other "
        "key, the difficulty will be automatically set "
        "to medium" << endl << "Choose difficulty level: ";
    cin >> choice;
    switch (choice) {
    case '1':
        dfc = 50;
        break;
    case '2':
        dfc = 25;
        break;
    case '3':
        dfc = 2;
        break;
    default:
        dfc = 100;
    }
    return dfc;
}

// Function to handle user input
void UserInput() {
    if (_kbhit()) {
        switch (_getch()) {
        case 'a':
            sDir = LEFT;
            break;
        case 'd':
            sDir = RIGHT;
            break;
        case 'w':
            sDir = UP;
            break;
        case 's':
            sDir = DOWN;
            break;
        case 'x':
            isGameOver = true;
            break;
        }
    }
}

// Main function / game looping function
int main() {
    string playerName;
    cout << "Enter your name: ";
    cin >> playerName;
    int dfc = SetDifficulty();
    system("cls");
    GameInit();
    while (!isGameOver) {
        GameRender(playerName);
        UserInput();
        UpdateGame();
        Sleep(dfc);
    }

    // Update the best score at the end of the game
    UpdateBestScore(playerScore);

    // Display final message
     system("cls");
    cout << "Game Over!\n";
    cout << playerName << "'s Final Score: " << playerScore << endl;
    cout << "Best Score: " << GetBestScore() << endl;

    return 0;
}
