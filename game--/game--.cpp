//PROGRAMMING FUNDAMENTALS
//PROJECT
//
//
//SOURCE CODE
#include "graphics.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <atomic>
#include <windows.h>

#pragma comment(lib, "graphics.lib")

using namespace std;

// Global variables
atomic<bool> running(true); // To control the threads
int playerX = 300, playerY = 400; // Player's initial position
int numBirds = 5; // Number of birds, will increase by 2 with each level
int reducingBirds;
int* birdX, * birdY; // Birds' positions
bool* birdActive; // To track active birds
bool* birdMovingRight; // Bird directions
int bulletX = -1, bulletY = -1; // Bullet position (-1 means no bullet)
bool bulletFired = false; // Bullet state
int aimmissed = 3; // Initial aim chances
int level = 1; // Current level
int score = 0; // Player's score

void drawScreen();
void updateGameLogic();
void clearScreen();
void initBirds();
void handleInput();
void aimmissing();
void nextLevel();
void drawPlayer(int x, int y);
void drawBird(int x, int y);
void drawBullet(int x, int y);
void drawBackground();
void purchase_lives();

int main() {
    srand((unsigned)time(0)); // Seed for random positions

    int gd = DETECT, gm;
    char driver[] = ""; // Changed to char array
    initgraph(&gd, &gm, driver);

    cout << "WELCOME TO THIS GAME" << endl;
    cout << "-----------------------" << endl;
    cout << " |    BIRD BLITZ    |" << endl;
    cout << "-----------------------" << endl;
    cout << "1: USE ARROW KEYS TO MOVE THE PLAYER LEFT || RIGHT" << endl;
    cout << "2: PRESS SPACEBAR TO SHOOT THE BIRD" << endl;
    cout << "YOU HAVE ONLY " << aimmissed << " CHANCES OF AIM; IF YOU MISS MORE THAN 3 AIMS, YOU WILL LOSE THE GAME" << endl;
    cout << "IF YOU WANT TO PLAY THE GAME, PRESS 'S' TO START OR 'X' TO EXIT" << endl;

    char cha;
    cin >> cha;

    if (cha == 'x' || cha == 'X') {
        cout << "THANKS FOR YOUR TIME" << endl;
        closegraph();
        return 0;
    }
    else if (cha == 's' || cha == 'S') {
        initBirds();

        // Hide console cursor
        CONSOLE_CURSOR_INFO cursorInfo;
        cursorInfo.bVisible = false;
        cursorInfo.dwSize = 1;
        SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);

        // Game loop
        while (running) {
            clearScreen();
            handleInput();
            updateGameLogic();
            drawScreen();
            delay(55); // Control game speed
        }

        closegraph();
    }

    return 0;
}

void initBirds() {
    reducingBirds = numBirds;
    birdX = new int[numBirds];
    birdY = new int[numBirds];
    birdActive = new bool[numBirds];
    birdMovingRight = new bool[numBirds];

    for (int i = 0; i < numBirds; i++) {
        birdX[i] = rand() % 600;
        birdY[i] = 50;
        birdActive[i] = true;
        birdMovingRight[i] = rand() % 2; // Random direction
    }
}

void clearScreen() {
    cleardevice();
    drawBackground(); // Draw the background each time we clear the screen
}

void drawBackground() {
    setbkcolor(COLOR(1, 206, 230));


    setfillstyle(SOLID_FILL, LIGHTGREEN);
    bar(0, getmaxy() / 1.5, getmaxx(), getmaxy());
}

void drawScreen() {
    drawPlayer(playerX, playerY);

    for (int i = 0; i < numBirds; i++) {
        if (birdActive[i]) {
            drawBird(birdX[i], birdY[i]);
        }
    }

    if (bulletFired) {
        drawBullet(bulletX, bulletY);
    }
}

void drawPlayer(int x, int y) {
    setcolor(BLACK);

    // Draw the circle at (200, 200) with a radius of 100
    circle(x, y, 20);


    // Set the fill style and color (solid fill with red color)


    // Fill the circle

    line(x, y + 50, x, y + 20);
    line(x, y + 35, x - 20, y + 40);
    line(x, y + 35, x + 20, y + 40);
    line(x, y + 50, x - 20, y + 60);
    line(x, y + 50, x + 20, y + 60);
}

void drawBird(int x, int y) {
    setcolor(YELLOW);
    ellipse(x, y, 0, 360, 20, 10);
    setfillstyle(SOLID_FILL, YELLOW);
    floodfill(x, y, YELLOW);

    setcolor(BLUE);
    circle(x + 10, y - 5, 3);
    setfillstyle(SOLID_FILL, BLUE);
    floodfill(x + 10, y - 5, BLUE);

    setcolor(RED);
    line(x + 20, y, x + 30, y);
}

void drawBullet(int x, int y) {
    setcolor(BLACK);
    rectangle(x - 2, y, x + 2, y - 10);
    setfillstyle(SOLID_FILL, BLACK);
    floodfill(x, y - 5, BLACK);
}

void updateGameLogic() {
    if (bulletFired) {
        bulletY -= 10;
        if (bulletY < 0) {
            aimmissing();
            bulletFired = false;
        }
    }

    for (int i = 0; i < numBirds; i++) {
        if (!birdActive[i]) continue;

        if (bulletFired && bulletX >= birdX[i] - 20 && bulletX <= birdX[i] + 20 &&
            bulletY >= birdY[i] - 10 && bulletY <= birdY[i] + 10) {
            birdActive[i] = false;
            bulletFired = false;
            reducingBirds--;
            score += 10;

            if (reducingBirds == 0) {
                cout << "CONGRATULATIONS, YOU'VE COMPLETED LEVEL " << level << "!" << endl;
                cout << "Your score for level " << level << " is: " << score << endl;
                nextLevel();
                purchase_lives();
            }
        }

        if (birdMovingRight[i]) {
            birdX[i] += 5;
            if (birdX[i] >= 640) birdMovingRight[i] = false;
        }
        else {
            birdX[i] -= 5;
            if (birdX[i] <= 0) birdMovingRight[i] = true;
        }
    }
}

void handleInput() {
    if (GetAsyncKeyState(VK_LEFT)) {
        if (playerX > 0) playerX -= 20;
    }
    if (GetAsyncKeyState(VK_RIGHT)) {
        if (playerX < 620) playerX += 20;
    }
    if (GetAsyncKeyState(VK_SPACE)) {
        if (!bulletFired) {
            bulletX = playerX;
            bulletY = playerY - 10;
            bulletFired = true;
        }
    }
    if (GetAsyncKeyState(VK_ESCAPE)) {
        running = false;
        cout << "GAME ENDED. THANKS FOR YOUR TIME" << endl;
        exit(0);
    }
}

void aimmissing() {
    aimmissed--;
    if (aimmissed == 0) {
        cout << "YOU HAVE EXCEEDED THE LIMIT OF AIMS" << endl;
        running = false;
    }
}

void nextLevel() {
    char nextLevelChoice;
    cout << "Congratulations! You've completed Level " << level << "!" << endl;
    cout << "Your score for this level: " << score << endl;

    cout << "Do you want to play the next level? Press 'N' to proceed or any other key to exit." << endl;
    cin >> nextLevelChoice;

    if (nextLevelChoice == 'n' || nextLevelChoice == 'N') {
        level++;
        numBirds += 2; // Increase the number of birds
        aimmissed = 4;// Reset aim chances to 3 for the new level
        aimmissed -= 1;
        cout << "Starting Level " << level << " with " << aimmissed << " aim chances!" << endl;

        purchase_lives(); // Allow the player to buy additional lives
        delete[] birdX;
        delete[] birdY;
        delete[] birdActive;
        delete[] birdMovingRight;
        initBirds();
    }
    else {
        running = false;
        cout << "GAME ENDED. THANK YOU FOR PLAYING!" << endl;
    }
}

void purchase_lives() {
    char life;
    int lifeCost = 50; // Cost to purchase additional choices
    cout << "You can purchase additional aim chances using your score!" << endl;
    cout << "Each additional chance costs " << lifeCost << " points. Current score: " << score << endl;

    while (score >= lifeCost) {
        cout << "Do you want to purchase an additional aim chance? (Y/N): ";
        cin >> life;
        if (life == 'Y' || life == 'y') {
            score -= lifeCost;
            aimmissed++;
            cout << "CONGRATULATIONS YOU HAD PURCHASED ONE EXTRA LIFE.. Remaining score: " << score << ", Total choices: " << aimmissed - 1 << endl;
            break;
        }
        else   if (score < lifeCost)
        {
            cout << "Insufficient score to purchase more chances!" << endl;
            break;
        }


    }

    if (score < lifeCost) {
        cout << "Insufficient score to purchase more chances!" << endl;
    }
}
