#include <iostream>
#include <vector>
#include <conio.h>    
#include <windows.h>  
#include <cmath>
#include <queue>
#include <cstdint> 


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
    uint16_t N;
    uint16_t cursorX;
    uint16_t cursorY;
    HANDLE hConsole;

   
    vector<uint8_t> grid;     
    vector<uint16_t> gScore;  
    vector<int16_t> parent;   


    inline int idx(int y, int x) const {
        return y * N + x;
    }

    void draw() {
        CONSOLE_CURSOR_INFO cursorInfo;
        cursorInfo.dwSize = 1;
        cursorInfo.bVisible = FALSE;
        SetConsoleCursorInfo(hConsole, &cursorInfo);

        COORD coord = { 0, 0 };
        SetConsoleCursorPosition(hConsole, coord);

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                int cellIdx = idx(i, j);

                if (i == cursorY && j == cursorX) {
                    SetConsoleTextAttribute(hConsole, 9);
                    cout << " *";
                    SetConsoleTextAttribute(hConsole, 7);
                }
                else {
                    uint8_t val = grid[cellIdx];
                    if (val == 0) {
                        cout << " .";
                    }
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

                if (j == N - 1) {
                    cout << "\n";
                }
            }
        }
    }

    int handleInput() {
        int key = _getch();
        if (key == esc) return 0;

        if (key == up || key == W || key == w) { if (cursorY > 0) cursorY--; return 1; }
        else if (key == down || key == S || key == s) { if (cursorY < N - 1) cursorY++; return 1; }
        else if (key == left || key == A || key == a) { if (cursorX > 0) cursorX--; return 1; }
        else if (key == right || key == D || key == d) { if (cursorX < N - 1) cursorX++; return 1; }

        else if (key == space || key == Enter) {
            int cellIdx = idx(cursorY, cursorX);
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

    Azirka(uint16_t size = 20) {
        N = size;
        cursorX = 1;
        cursorY = 1;
        hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

        
        grid.assign(N * N, 0);
        gScore.assign(N * N, INF_SCORE);
        parent.assign(N * N, -1);

        grid[idx(1, 1)] = 2;                  
        grid[idx(N - 1, N - 1)] = 3;       
    }

    COORD findStart() {
        COORD temp = { -1, -1 };
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (grid[idx(i, j)] == 2) {
                    temp.X = j;
                    temp.Y = i;
                    return temp;
                }
            }
        }
        return temp;
    }

    COORD findFinish() {
        COORD temp = { -1, -1 };
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (grid[idx(i, j)] == 3) {
                    temp.X = j;
                    temp.Y = i;
                    return temp;
                }
            }
        }
        return temp;
    }

    uint16_t hScore(COORD Current, COORD finish) {
        return static_cast<uint16_t>(abs(Current.X - finish.X) + abs(Current.Y - finish.Y));
    }

    uint16_t getStepCost(COORD current, COORD neighbor) {
        if (current.X != neighbor.X && current.Y != neighbor.Y) {
            return 14;
        }
        return 10;
    }

    void searchPath() {
        
        for (int i = 0; i < N * N; i++) {
            if (grid[i] == 4) {
                grid[i] = 0;
            }
        }

        COORD finish = findFinish();
        COORD start = findStart();

        if (start.X == -1 || finish.X == -1) return;

        gScore.assign(N * N, INF_SCORE);
        gScore[idx(start.Y, start.X)] = 0;
        parent.assign(N * N, -1);

        priority_queue<Node> openSet;

        Node startNode;
        startNode.coord = start;
        startNode.fScore = hScore(start, finish);
        openSet.push(startNode);

       
        vector<bool> closedSet(N * N, false);

        bool pathFound = false;

        while (!openSet.empty()) {
            Node current = openSet.top();
            openSet.pop();
            COORD currCoord = current.coord;
            int currIdx = idx(currCoord.Y, currCoord.X);

            if (currCoord.X == finish.X && currCoord.Y == finish.Y) {
                pathFound = true;
                break;
            }

            if (closedSet[currIdx]) {
                continue;
            }

            closedSet[currIdx] = true;

            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) continue;

                    COORD neighbor;
                    neighbor.X = currCoord.X + dx;
                    neighbor.Y = currCoord.Y + dy;

                    if (neighbor.X >= 0 && neighbor.X < N && neighbor.Y >= 0 && neighbor.Y < N) {
                        int neighborIdx = idx(neighbor.Y, neighbor.X);

                        if (grid[neighborIdx] != 1 && !closedSet[neighborIdx]) {
                            uint16_t tentative_g = gScore[currIdx] + getStepCost(currCoord, neighbor);

                            if (tentative_g < gScore[neighborIdx]) {
                                parent[neighborIdx] = currIdx;
                                gScore[neighborIdx] = tentative_g;
                                uint16_t f = tentative_g + hScore(neighbor, finish);

                                Node neighborNode;
                                neighborNode.coord = neighbor;
                                neighborNode.fScore = f;
                                openSet.push(neighborNode);
                            }
                        }
                    }
                }
            }
        }

        if (pathFound) {
            int finishIdx = idx(finish.Y, finish.X);
            int startIdx = idx(start.Y, start.X);
            int currIdx = parent[finishIdx];

            while (currIdx != startIdx && currIdx != -1) {
                if (grid[currIdx] == 0) {
                    grid[currIdx] = 4;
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
            int inputResult = handleInput();

            if (inputResult == 0) {
                break;
            }

            if (inputResult == 2) {
                searchPath();
            }

            draw();
        }
    }
};

int main() {
    Azirka simulation(25);
    simulation.run();

    return 0;
}