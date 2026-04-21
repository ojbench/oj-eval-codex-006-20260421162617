#ifndef CLIENT_H
#define CLIENT_H

#include <iostream>
#include <utility>

extern int rows;         // The count of rows of the game map.
extern int columns;      // The count of columns of the game map.
extern int total_mines;  // The count of mines of the game map.

// You MUST NOT use any other external variables except for rows, columns and total_mines.

/**
 * @brief The definition of function Execute(int, int, bool)
 *
 * @details This function is designed to take a step when player the client's (or player's) role, and the implementation
 * of it has been finished by TA. (I hope my comments in code would be easy to understand T_T) If you do not understand
 * the contents, please ask TA for help immediately!!!
 *
 * @param r The row coordinate (0-based) of the block to be visited.
 * @param c The column coordinate (0-based) of the block to be visited.
 * @param type The type of operation to a certain block.
 * If type == 0, we'll execute VisitBlock(row, column).
 * If type == 1, we'll execute MarkMine(row, column).
 * If type == 2, we'll execute AutoExplore(row, column).
 * You should not call this function with other type values.
 */
void Execute(int r, int c, int type);

/**
 * @brief The definition of function InitGame()
 *
 * @details This function is designed to initialize the game. It should be called at the beginning of the game, which
 * will read the scale of the game map and the first step taken by the server (see README).
 */
namespace {
constexpr int MAXN_C = 35;
char view_map[MAXN_C][MAXN_C];
}

void InitGame() {
  // Initialize internal view as unknown
  for (int i = 0; i < MAXN_C; ++i) {
    for (int j = 0; j < MAXN_C; ++j) view_map[i][j] = '?';
  }
  int first_row, first_column;
  std::cin >> first_row >> first_column;
  Execute(first_row, first_column, 0);
}

/**
 * @brief The definition of function ReadMap()
 *
 * @details This function is designed to read the game map from stdin when playing the client's (or player's) role.
 * Since the client (or player) can only get the limited information of the game map, so if there is a 3 * 3 map as
 * above and only the block (2, 0) has been visited, the stdin would be
 *     ???
 *     12?
 *     01?
 */
void ReadMap() {
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      char ch;
      std::cin >> ch;
      view_map[i][j] = ch;
    }
  }
}

/**
 * @brief The definition of function Decide()
 *
 * @details This function is designed to decide the next step when playing the client's (or player's) role. Open up your
 * mind and make your decision here! Caution: you can only execute once in this function.
 */
static inline bool inb_c(int r, int c) { return r >= 0 && r < rows && c >= 0 && c < columns; }

void Decide() {
  // Rule 1: If a number cell has all its mines marked, auto-explore
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      char ch = view_map[i][j];
      if (ch >= '0' && ch <= '8') {
        int number = ch - '0';
        int marked = 0, unknown = 0;
        for (int dr = -1; dr <= 1; ++dr) {
          for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = i + dr, nc = j + dc;
            if (!inb_c(nr, nc)) continue;
            if (view_map[nr][nc] == '@') ++marked;
            if (view_map[nr][nc] == '?') ++unknown;
          }
        }
        if (marked == number && unknown > 0) {
          Execute(i, j, 2);
          return;
        }
      }
    }
  }

  // Rule 2: If number - marked == unknown, mark one unknown neighbor
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      char ch = view_map[i][j];
      if (ch >= '0' && ch <= '8') {
        int number = ch - '0';
        int marked = 0, unknown = 0; int tu = -1, tv = -1;
        for (int dr = -1; dr <= 1; ++dr) {
          for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = i + dr, nc = j + dc;
            if (!inb_c(nr, nc)) continue;
            if (view_map[nr][nc] == '@') ++marked;
            if (view_map[nr][nc] == '?') { ++unknown; tu = nr; tv = nc; }
          }
        }
        if (unknown > 0 && number - marked == unknown) {
          Execute(tu, tv, 1);
          return;
        }
      }
    }
  }

  // Fallback: visit the first unknown cell
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      if (view_map[i][j] == '?') {
        Execute(i, j, 0);
        return;
      }
    }
  }
}

#endif
