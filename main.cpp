#include "raylib.h"
#include <string>
using namespace std;

const int SIZE = 24;        // grid is SIZE x SIZE
const int COLORS = 11;      // codes 0 to 10
const int CELL = 20;        // one pixel cell on screen

// ----- the artwork: each number is a color code -----
int art[SIZE][SIZE] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0,10,10,10,10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0,10,10,10,10,10,10, 0, 0, 0, 0, 0, 0, 0, 0,10,10,10,10,10, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,10,10,10, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 2, 2, 1, 2, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 0, 0, 1, 2, 2, 2, 2, 1, 2, 2, 2, 1, 0, 0, 0, 0, 0, 0, 0},
    { 0, 0, 0, 1, 1, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 1, 1, 0, 0, 0},
    { 0, 0, 9, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 5, 0, 0},
    { 0, 0, 9, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 5, 0, 0},
    { 0, 0, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 0, 0},
    { 0, 0, 0, 1, 1, 3, 3, 3, 3, 1, 1, 1, 1, 1, 1, 3, 3, 3, 3, 1, 1, 0, 0, 0},
    { 0, 0, 0, 0, 0, 3, 4, 4, 3, 0, 0, 0, 0, 0, 0, 3, 4, 4, 3, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 3, 4, 4, 3, 0, 0, 0, 0, 0, 0, 3, 4, 4, 3, 0, 0, 0, 0, 0},
    { 0, 0, 0, 0, 0, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 0, 0, 0, 0, 0},
    { 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6},
    { 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6},
    { 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6},
    { 6, 6,10,10,10,10, 6, 6, 6, 6,10,10,10,10, 6, 6, 6, 6,10,10,10,10, 6, 6},
    { 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6},
    { 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6}
};

string colorName[COLORS] = {"Sky Blue", "Car Red", "Window Glass", "Tire Black",
    "Rim Silver", "Headlight Yellow", "Road Gray", "Hood Shine",
    "Chrome Bumper", "Tail Light", "Cloud White"};

// turns a color code into a real color
Color getColor(int code) {
    switch (code) {
        case 0:  return Color{120, 190, 235, 255};
        case 1:  return Color{205,  40,  50, 255};
        case 2:  return Color{ 70, 120, 175, 255};
        case 3:  return Color{ 30,  30,  35, 255};
        case 4:  return Color{200, 205, 215, 255};
        case 5:  return Color{255, 220,  60, 255};
        case 6:  return Color{ 85,  85,  95, 255};
        case 7:  return Color{240, 120, 120, 255};
        case 8:  return Color{170, 180, 195, 255};
        case 9:  return Color{120,  15,  25, 255};
        case 10:  return Color{245, 245, 250, 255};
        default: return BLACK;
    }
}

void drawBox(int x, int y, int w, int h) {
    DrawRectangle(x, y, w, h, Color{30, 40, 60, 255});
    DrawRectangleLines(x, y, w, h, Color{100, 130, 170, 255});
}

void write(string text, int x, int y, int fontSize, Color color) {
    DrawText(text.c_str(), x, y, fontSize, color);
}

int main() {
    string title = "RED SPORTS CAR";
    string theme = "Theme: Automotive Pixel Gallery (24x24)";
    string student = "Student: Emaan";
    string rollNo = "Roll No: YOUR-ROLL-NO";
    string section = "Section: YOUR-SECTION";
    string cardLabel = "Card #01";

    // count every color by scanning the 2D array
    int count[COLORS] = {0};
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            count[art[r][c]]++;

    int total = SIZE * SIZE;
    int artPixels = total - count[0];
    int colorsUsed = 0;
    for (int i = 0; i < COLORS; i++)
        if (count[i] > 0) colorsUsed++;

    InitWindow(900, 760, "Pixel Art Gallery Card");
    SetTargetFPS(60);
    int frame = 0;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{12, 14, 28, 255});

        // Box 1: outer frame
        DrawRectangleLines(20, 20, 860, 720, Color{100, 130, 170, 255});

        // Box 2: header
        drawBox(40, 40, 820, 80);
        write(title, 60, 52, 30, RAYWHITE);
        write(theme, 60, 90, 20, SKYBLUE);

        // Box 3: canvas
        drawBox(40, 140, 520, 500);
        int startX = 60, startY = 150;   // (520-480)/2 and (500-480)/2 margins
        for (int r = 0; r < SIZE; r++) {
            for (int c = 0; c < SIZE; c++) {
                int x = startX + c * CELL;
                int y = startY + r * CELL;
                DrawRectangle(x, y, CELL, CELL, getColor(art[r][c]));
                DrawRectangleLines(x, y, CELL, CELL, Color{50, 60, 90, 255});
            }
        }

        // Box 4: legend and stats
        drawBox(580, 140, 280, 500);
        write("COLOR LEGEND", 600, 155, 20, RAYWHITE);
        for (int i = 0; i < COLORS; i++) {
            int y = 190 + i * 33;
            DrawRectangle(600, y, 20, 20, getColor(i));
            DrawRectangleLines(600, y, 20, 20, RAYWHITE);
            write(to_string(i) + " - " + colorName[i], 630, y + 2, 16, RAYWHITE);
            write(to_string(count[i]) + " px", 795, y + 2, 16, SKYBLUE);
        }
        write("Total Cells: " + to_string(total), 600, 563, 16, LIGHTGRAY);
        write("Artwork Pixels: " + to_string(artPixels), 600, 587, 16, LIGHTGRAY);
        write("Colors Used: " + to_string(colorsUsed), 600, 611, 16, LIGHTGRAY);

        // Box 5: footer
        drawBox(40, 660, 820, 60);
        write(student, 60, 681, 18, RAYWHITE);
        write(rollNo, 260, 681, 18, RAYWHITE);
        write(section, 520, 681, 18, RAYWHITE);
        write(cardLabel, 770, 681, 18, SKYBLUE);

        EndDrawing();

        frame++;
        if (frame == 10) TakeScreenshot("output.png");
    }

    CloseWindow();
    return 0;
}
