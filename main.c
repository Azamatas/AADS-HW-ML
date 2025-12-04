#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 19
#define HEIGHT 10
#define MAX_ROBOTS 10
#define MAX_STEPS_PER_ROBOT 800
#define MAX_CAND 200

const int dx[4] = { 0, 1, 0, -1 };
const int dy[4] = { -1, 0, 1, 0 };
const char dirChar[4] = { 'U', 'R', 'D', 'L' };

static char baseGrid[HEIGHT][WIDTH];

static int candX[MAX_CAND];
static int candY[MAX_CAND];
static int candCount = 0;
static unsigned short visitedGen[MAX_ROBOTS][HEIGHT][WIDTH][4];
static unsigned short curGen = 1;

typedef struct {
    int x, y;
    int dir;
    int alive;
} Robot;

typedef struct {
    signed char dir[MAX_CAND];
    int score;
} Solution;

int charToDir(char c) {
    switch (c) {
        case 'U': return 0;
        case 'R': return 1;
        case 'D': return 2;
        case 'L': return 3;
        default:  return 0;
    }
}

void build_grid_from_solution(const Solution *sol, char grid[HEIGHT][WIDTH]) {
    int x, y;

    for (y = 0; y < HEIGHT; ++y) {
        for (x = 0; x < WIDTH; ++x) {
            grid[y][x] = baseGrid[y][x];
        }
    }

    for (int i = 0; i < candCount; ++i) {
        int cx = candX[i];
        int cy = candY[i];
        if (sol->dir[i] >= 0) {
            char cell = grid[cy][cx];
            if (cell == '.' || cell == 'U' || cell == 'R' || cell == 'D' || cell == 'L') {
                grid[cy][cx] = dirChar[(int)sol->dir[i]];
            }
        }
    }
}

int simulate_solution(const Solution *sol, const Robot initialRobots[MAX_ROBOTS], int robotCount) {
    char grid[HEIGHT][WIDTH];
    Robot robots[MAX_ROBOTS];

    build_grid_from_solution(sol, grid);

    for (int r = 0; r < robotCount; ++r) {
        robots[r] = initialRobots[r];
    }

    ++curGen;
    if (curGen == 0) {
        memset(visitedGen, 0, sizeof(visitedGen));
        curGen = 1;
    }

    for (int r = 0; r < robotCount; ++r) {
        if (!robots[r].alive) continue;

        int x = robots[r].x;
        int y = robots[r].y;
        char cell = grid[y][x];
        if      (cell == 'U') robots[r].dir = 0;
        else if (cell == 'R') robots[r].dir = 1;
        else if (cell == 'D') robots[r].dir = 2;
        else if (cell == 'L') robots[r].dir = 3;
        visitedGen[r][y][x][robots[r].dir] = curGen;
    }

    int score = 0;

    for (int step = 0; step < MAX_STEPS_PER_ROBOT; ++step) {
        int aliveCount = 0;
        for (int r = 0; r < robotCount; ++r) {
            if (robots[r].alive) ++aliveCount;
        }
        if (aliveCount == 0) break;
        score += aliveCount;
        for (int r = 0; r < robotCount; ++r) {
            if (!robots[r].alive) continue;

            Robot *rb = &robots[r];

            rb->x = (rb->x + dx[rb->dir] + WIDTH) % WIDTH;
            rb->y = (rb->y + dy[rb->dir] + HEIGHT) % HEIGHT;

            char cell = grid[rb->y][rb->x];

            if (cell == '#') {
                rb->alive = 0;
                continue;
            }

            // Change direction on arrow
            if      (cell == 'U') rb->dir = 0;
            else if (cell == 'R') rb->dir = 1;
            else if (cell == 'D') rb->dir = 2;
            else if (cell == 'L') rb->dir = 3;

            // Kill if state (pos+dir) was already visited for this robot
            if (visitedGen[r][rb->y][rb->x][rb->dir] == curGen) {
                rb->alive = 0;
            } else {
                visitedGen[r][rb->y][rb->x][rb->dir] = curGen;
            }
        }
    }

    return score;
}


void copy_solution(const Solution *src, Solution *dst) {
    memcpy(dst, src, sizeof(Solution));
}

void random_init_solution(Solution *sol) {
    for (int i = 0; i < candCount; ++i) {
        if (rand() % 100 < 70) sol->dir[i] = -1;
        else sol->dir[i] = rand() % 4;
    }
    sol->score = 0;
}

void random_mutation(Solution *sol) {
    int howMany = 1 + rand() % 4;
    for (int k = 0; k < howMany; ++k) {
        if (candCount == 0) return;
        int i = rand() % candCount;
        int op = rand() % 3;

        if (op == 0) {
            // toggle on/off
            if (sol->dir[i] == -1) sol->dir[i] = rand() % 4;
            else sol->dir[i] = -1;
        } else if (op == 1) {
            // rotate direction if arrow exists
            if (sol->dir[i] != -1) {
                sol->dir[i] = (sol->dir[i] + 1 + (rand() & 1)) & 3;
            }
        } else {
            // random direction (force arrow)
            sol->dir[i] = rand() % 4;
        }
    }
}

void output_solution(const Solution *sol) {
    int first = 1;
    for (int i = 0; i < candCount; ++i) {
        if (sol->dir[i] < 0) continue;
        int x = candX[i];
        int y = candY[i];
        char d = dirChar[(int)sol->dir[i]];
        if (!first) {
            printf(" ");
        }
        printf("%d %d %c", x, y, d);
        first = 0;
    }
    if (first) {
        printf("WAIT");
    }
    printf("\n");
}

int main(void) {
    srand(42);

    int turn = 0;

    while (1) {
        char line[64];
        for (int y = 0; y < HEIGHT; ++y) {
            if (scanf("%s", line) != 1) {
                return 0;
            }
            for (int x = 0; x < WIDTH; ++x) {
                baseGrid[y][x] = line[x];
            }
        }

        int robotCount;
        if (scanf("%d", &robotCount) != 1) {
            return 0;
        }

        Robot initialRobots[MAX_ROBOTS];

        for (int i = 0; i < robotCount; ++i) {
            int x, y;
            char dchar;
            scanf("%d %d %c", &x, &y, &dchar);
            initialRobots[i].x = x;
            initialRobots[i].y = y;
            initialRobots[i].dir = charToDir(dchar);
            initialRobots[i].alive = 1;
        }

        if (turn == 0) {
            candCount = 0;
            for (int y = 0; y < HEIGHT; ++y) {
                for (int x = 0; x < WIDTH; ++x) {
                    if (baseGrid[y][x] == '.') {
                        if (candCount < MAX_CAND) {
                            candX[candCount] = x;
                            candY[candCount] = y;
                            ++candCount;
                        }
                    }
                }
            }

            Solution best, cur, cand;
            for (int i = 0; i < candCount; ++i) {
                best.dir[i] = -1;
            }
            best.score = simulate_solution(&best, initialRobots, robotCount);
            random_init_solution(&cur);
            cur.score = simulate_solution(&cur, initialRobots, robotCount);
            if (cur.score > best.score) {
                best = cur;
            } else {
                cur = best;
            }

            clock_t start = clock();
            while ((double)(clock() - start) / CLOCKS_PER_SEC < 0.09) {
                copy_solution(&cur, &cand);
                random_mutation(&cand);
                int s = simulate_solution(&cand, initialRobots, robotCount);
                if (s >= cur.score) {
                    cand.score = s;
                    cur = cand;
                    if (s > best.score) {
                        best = cand;
                    }
                }
            }

            output_solution(&best);
        } else {
            printf("WAIT\n");
        }
        fflush(stdout);
        ++turn;
    }
}
