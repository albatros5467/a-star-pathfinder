## Interactive A* Pathfinding Visualizer (C++)

An interactive console visualizer for the **A\*** shortest-path algorithm supporting 8-directional movement (including diagonal steps), written in C++ using the Windows API.

It allows placing and removing obstacles in real time and immediately seeing the recalculated optimal path from Start (`S`) to Finish (`F`).

![Demo](docs/demo.gif)

## Features

- **8-directional A\*** with step costs of `10` (orthogonal) and `14` (diagonal, approximating $10\sqrt{2}$).
- **Octile heuristic** scaled to match `getStepCost` (`10 / 14`):
  h = 14 * min(dx, dy) + 10 * |dx - dy|
  Provides a well-scaled estimate for diagonal movement, minimizing unnecessary node expansions.
- **Cached Start and Finish indices** (`startIdx`, `finishIdx`) to avoid scanning the entire grid on every path recalculation.
- **Incremental path cleanup** (`lastPath`) that clears only the previous path cells instead of iterating over all N^2 cells.
- **Compact memory layout** using `<cstdint>` types tailored for grids up to `50×50` (2,500 cells).

## Controls

| Key | Action |
| :--- | :--- |
| `W` `A` `S` `D` or Arrow Keys | Move cursor (`*`) |
| `Space` or `Enter` | Toggle wall / obstacle (`#`) |
| `Esc` | Exit program |

### Grid Legend

- `.` — Empty cell (`0`)
- `#` — Wall / obstacle (`1`)
- `S` — Start (`2`)
- `F` — Finish (`3`)
- `o` — Computed path (`4`)
- `*` — Editor cursor

## Architecture & Data Structures

The 2D grid is flattened into 1D `std::vector` containers indexed via `idx(y, x) = y * N + x` for better cache locality.

| Member / Variable | Type | Purpose |
| :--- | :--- | :--- |
| `grid` | `vector<uint8_t>` | Cell states (`0`–`4`). |
| `gScore` | `vector<uint16_t>` | Lowest known path cost from Start to each cell (`INF_SCORE = 60000`). |
| `parent` | `vector<int16_t>` | Index of the previous cell on the optimal path (`-1` if none). |
| `lastPath` | `vector<int16_t>` | Indices of the previous path cells cleanup. |
| `openSet` | `priority_queue<Node>` | Min-heap of candidate nodes ordered by lowest `fScore` (`fScore > other.fScore`). |
| `closedSet` | `vector<bool>` | Tracks already expanded nodes and discards stale duplicates from `openSet`. |
| `N`, `cursorX`, `cursorY` | `uint8_t` | Grid dimension (`<= 50`) and cursor coordinates. |

## Design Trade-offs & Limitations

- **Grid size limit (`MAX_GRID_SIZE = 50`):** `int16_t` for `parent` (max `32,767`) and `uint16_t` for `gScore` (max `65,535`, `INF_SCORE = 60000`) are intentionally chosen to keep memory usage low. Scaling to larger grids (e.g., `200×200`) requires switching to `int32_t` / `uint32_t`.
- **Tie-breaking:** When multiple shortest paths share the same `fScore`, adding a wall nearby can shift the chosen diagonal due to `priority_queue` ordering; both resulting paths remain optimal.
- **Corner cutting:** The current implementation allows diagonal steps between two adjacent orthogonal walls as long as the destination cell is open.
- **Platform dependency:** Relies on Windows API (`windows.h`, `conio.h`) for console cursor positioning, text coloring, and non-blocking key input.

## Build & Run (Windows)

### Visual Studio
Open `Azirka.cpp` in Visual Studio 2022 as a Console App project and build in `Debug` or `Release` mode.

### MinGW / g++
```bash
g++ -O2 -std=c++17 Azirka.cpp -o azirka.exe
./azirka.exe
