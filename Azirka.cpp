#include <iostream>
#include <vector>
#include <conio.h>
#include <windows.h>
#include <cmath>
#include <queue>
#include <cstdint>
#include <algorithm>

#define up    72
#define down  80
#define left  75
#define right 77
#define space 32
#define esc   27
#define W     87
#define A     65
#define S     83
#define D     68
#define w     119
#define a     97
#define s     115
#define d     100
#define Enter 13

using namespace std;

const uint16_t MAX_GRID_SIZE = 50;
const uint16_t INF_SCORE = 60000;

struct Node {
    COORD coord;
    uint16_t fScore;

    bool operator<(const Node& other) const {
        return fScore > other.fScore;
    }
};

class Azirka {
private:
    uint8_t N;
    uint8_t cursorX;
    uint8_t cursorY;
    HANDLE hConsole;

    int16_t startIdx = -1;
    int16_t finishIdx = -1;

    vector<uint8_t> grid;
    vector<uint16_t> gScore;
    vector<int16_t> parent;
    vector<int16_t> lastPath;

    inline int16_t idx(int16_t y, int16_t x) const {
        return static_cast<int16_t>(y * N + x);
    }

    inline COORD idxToCoord(int16_t cellIdx) const {
        COORD c;
        c.X = static_cast<SHORT>(cellIdx % N);
        c.Y = static_cast<SHORT>(cellIdx / N);
        return c;
    }

    void clearLastPath() {
        for (int16_t cellIdx : lastPath) {
            if (grid[cellIdx] == 4) {
                grid[cellIdx] = 0;
            }
        }
        lastPath.clear();
    }

    void draw() {
        CONSOLE_CURSOR_INFO cursorInfo;
        cursorInfo.dwSize = 1;
        cursorInfo.bVisible = FALSE;
        SetConsoleCursorInfo(hConsole, &cursorInfo);

        COORD coord = { 0, 0 };
        SetConsoleCursorPosition(hConsole, coord);

        for (uint8_t i = 0; i < N; i++) {
            for (uint8_t j = 0; j < N; j++) {
                int16_t cellIdx = idx(i, j);

                if (i == cursorY && j == cursorX) {
                    SetConsoleTextAttribute(hConsole, 9);
                    cout << " *";
                    SetConsoleTextAttribute(hConsole, 7);
                }
                else {
                    uint8_t val = grid[cellIdx];
                    if (val == 0) cout << " .";
                    else if (val == 1) {
                        SetConsoleTextAttribute(hConsole, 12);
                        cout << " #";
                        SetConsoleTextAttribute(hConsole, 7);
                    }
                    else if (val == 2) {
                        SetConsoleTextAttribute(hConsole, 10);
                        cout << " S";
                        SetConsoleTextAttribute(hConsole, 7);
                    }
                    else if (val == 3) {
                        SetConsoleTextAttribute(hConsole, 11);
                        cout << " F";
                        SetConsoleTextAttribute(hConsole, 7);
                    }
                    else if (val == 4) {
                        SetConsoleTextAttribute(hConsole, 14);
                        cout << " o";
                        SetConsoleTextAttribute(hConsole, 7);
                    }
                }

                if (j == N - 1) cout << "\n";
            }
        }
    }

    uint8_t handleInput() {
        int key = _getch();
        if (key == esc) return 0;

        if (key == up || key == W || key == w) { if (cursorY > 0) cursorY--; return 1; }
        else if (key == down || key == S || key == s) { if (cursorY < N - 1) cursorY++; return 1; }
        else if (key == left || key == A || key == a) { if (cursorX > 0) cursorX--; return 1; }
        else if (key == right || key == D || key == d) { if (cursorX < N - 1) cursorX++; return 1; }
        else if (key == space || key == Enter) {
            int16_t cellIdx = idx(cursorY, cursorX);
            if (grid[cellIdx] == 0 || grid[cellIdx] == 4) {
                grid[cellIdx] = 1;
                return 2;
            }
            else if (grid[cellIdx] == 1) {
                grid[cellIdx] = 0;
                return 2;
            }
        }
        return 1;
    }

public:
    Azirka(uint8_t size = 20) {
        N = (size > MAX_GRID_SIZE) ? static_cast<uint8_t>(MAX_GRID_SIZE) : size;
        cursorX = 1;
        cursorY = 1;
        hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

        const uint16_t totalCells = static_cast<uint16_t>(N) * N;
        grid.assign(totalCells, 0);
        gScore.assign(totalCells, INF_SCORE);
        parent.assign(totalCells, -1);

        setStart(1, 1);
        setFinish(N - 1, N - 1);
    }

    void setStart(uint8_t x, uint8_t y) {
        if (startIdx != -1) grid[startIdx] = 0;
        startIdx = idx(y, x);
        grid[startIdx] = 2;
    }

    void setFinish(uint8_t x, uint8_t y) {
        if (finishIdx != -1) grid[finishIdx] = 0;
        finishIdx = idx(y, x);
        grid[finishIdx] = 3;
    }

    uint16_t hScore(COORD current, COORD finish) const {
        int16_t dx = abs(static_cast<int16_t>(current.X) - static_cast<int16_t>(finish.X));
        int16_t dy = abs(static_cast<int16_t>(current.Y) - static_cast<int16_t>(finish.Y));
        return static_cast<uint16_t>(14 * min(dx, dy) + 10 * abs(dx - dy));
    }

    uint16_t getStepCost(COORD current, COORD neighbor) const {
        return (current.X != neighbor.X && current.Y != neighbor.Y) ? 14 : 10;
    }

    void searchPath() {
        clearLastPath();
        if (startIdx == -1 || finishIdx == -1) return;

        COORD start = idxToCoord(startIdx);
        COORD finish = idxToCoord(finishIdx);

        const uint16_t totalCells = static_cast<uint16_t>(N) * N;
        gScore.assign(totalCells, INF_SCORE);
        gScore[startIdx] = 0;
        parent.assign(totalCells, -1);

        priority_queue<Node> openSet;
        openSet.push({ start, hScore(start, finish) });

        vector<bool> closedSet(totalCells, false);
        bool pathFound = false;

        while (!openSet.empty()) {
            Node current = openSet.top();
            openSet.pop();

            COORD currCoord = current.coord;
            int16_t currIdx = idx(currCoord.Y, currCoord.X);

            if (currIdx == finishIdx) {
                pathFound = true;
                break;
            }

            if (closedSet[currIdx]) continue;
            closedSet[currIdx] = true;

            for (int8_t dx = -1; dx <= 1; dx++) {
                for (int8_t dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) continue;

                    int16_t nx = static_cast<int16_t>(currCoord.X) + dx;
                    int16_t ny = static_cast<int16_t>(currCoord.Y) + dy;

                    if (nx >= 0 && nx < N && ny >= 0 && ny < N) {
                        int16_t neighborIdx = idx(ny, nx);
                        if (grid[neighborIdx] != 1 && !closedSet[neighborIdx]) {
                            COORD neighbor = { static_cast<SHORT>(nx), static_cast<SHORT>(ny) };
                            uint16_t tentative_g = static_cast<uint16_t>(gScore[currIdx] + getStepCost(currCoord, neighbor));

                            if (tentative_g < gScore[neighborIdx]) {
                                parent[neighborIdx] = currIdx;
                                gScore[neighborIdx] = tentative_g;
                                uint16_t f = static_cast<uint16_t>(tentative_g + hScore(neighbor, finish));
                                openSet.push({ neighbor, f });
                            }
                        }
                    }
                }
            }
        }

        if (pathFound) {
            int16_t currIdx = parent[finishIdx];
            while (currIdx != startIdx && currIdx != -1) {
                if (grid[currIdx] == 0) {
                    grid[currIdx] = 4;
                    lastPath.push_back(currIdx);
                }
                currIdx = parent[currIdx];
            }
        }
    }

    void run() {
        system("cls");
        searchPath();
        draw();

        while (true) {
            uint8_t inputResult = handleInput();
            if (inputResult == 0) break;
            if (inputResult == 2) searchPath();
            draw();
        }
    }
};

int main() {
    Azirka simulation(25);
    simulation.run();
    return 0;
}
