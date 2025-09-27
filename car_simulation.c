#include <stdio.h>
#include <unistd.h>
#include <string.h>

#define ROWS 14
#define COLS 41
#define MAX_CARS 5

char map[ROWS][COLS] = {
    "W Montgomery Ave ..---..---..---..---..\n",
    "                 ..---..---..---..---..\n",
    "                 ||   ||   ||   ||   ||\n",
    "                 ||   ||   ||   ||   ||\n",
    "                 ||   ||   ||   ||   ||\n",
    "Cecil B Moore    ..---..---..---..---..\n",
    "                 ..---..---..---..---..\n",
    "                 ||   ||   ||   ||   ||\n",
    "                 ||   ||   ||   ||   ||\n",
    "                 ||   ||   ||   ||   ||\n",
    "W Oxford St      ..---..---..---..---..\n",
    "                 ..---..---..---..---..\n",
    "                 N     N    N    N    N\n",
    "                 16   15  Broad  13  12\n"
};

// Store underlying map characters under cars
char road[ROWS][COLS];

typedef struct {
    char id;
    int row, col;
    int dr, dc;  // direction (row, col)
} Car;

int cols_down[5] = {17, 22, 27, 32, 37};
int cols_up[5]= {18, 23, 28, 33, 38};
int cols_right[3]= {1, 6, 11};
int rows_left[3]= {0, 5, 10};

// potention_next [] = {}
// for(int ind = 5; ind )


Car cars[MAX_CARS] = {
    {'A', 3, 21, 1, 0},  // On '|', moving down
    {'B', 5, 25, 0, 1},  // On '-', moving right
    {'C', 3, 33, 1, 0},  // On '|', moving down
    {'D', 10, 27, 0, -1},// On '-', moving left
    {'E', 8, 17, -1, 0}  // On '|', moving up
};

void initRoad() {
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            road[i][j] = map[i][j];
}

// Check if position is within bounds
int inBounds(int r, int c) {
    return r >= 0 && r < ROWS && c >= 0 && c < COLS - 1; // -1 to skip '\n'
}

// Update car direction if it's on a '.'
void updateDirection(Car *car, char below) {
    if (below == '.') {
        // Rotate direction 90 degrees: (dr, dc) → (dc, -dr)
        int temp = car->dr;
        car->dr = car->dc;
        car->dc = -temp;
    }
}

// Move cars
void moveCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        Car *car = &cars[i];
        
        // Restore the previous map character
        map[car->row][car->col] = road[car->row][car->col];

        int nextR = car->row + car->dr;
        int nextC = car->col + car->dc;

        if (!inBounds(nextR, nextC)) {
            // Reverse direction on boundary
            car->dr *= -1;
            car->dc *= -1;
            nextR = car->row + car->dr;
            nextC = car->col + car->dc;
        }

        char nextChar = map[nextR][nextC];
        if (nextChar == '|' || nextChar == '-' || nextChar == '.') {
            updateDirection(car, nextChar);
            car->row = nextR;
            car->col = nextC;
        } else {
            // If blocked, reverse direction
            car->dr *= -1;
            car->dc *= -1;
        }

        map[car->row][car->col] = car->id;
    }
}

// Print the map
void printMap() {
    for (int i = 0; i < ROWS; i++) {
        printf("%s", map[i]);
    }
}

int main() {
    initRoad();

    while (1) {
        // system("clear"); // Use "cls" on Windows
        moveCars();
        printMap();
        // usleep(300000); // 300ms
    }

    return 0;
}