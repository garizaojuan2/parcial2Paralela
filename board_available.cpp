/**
 * @file board_available.cpp
 * @brief 4x4 Sliding Puzzle Available Moves Finder
 * 
* This program analyzes a 4x4 sliding puzzle board configuration and determines
 * all valid moves that can be made from the current state.
 */
#include <iostream>
#include <string>

using namespace std;

/**
 * @brief Finds and displays all available moves for the current board state
 *
 */
void listAvailable(const string &board){
  // TODO: Complete the code
  size_t pos = board.find('#');
  int r = pos / 4;
  int c = pos % 4;
  if (r > 0) cout << "UP\n";
  if (r < 3) cout << "DOWN\n";
  if (c > 0) cout << "LEFT\n";
  if (c < 3) cout << "RIGHT\n";
}
/**
 * @brief Main function - program entry point
 * 
 * Reads the board configuration from standard input and displays all
 * available moves based on the empty space position.
 */
int main(){
      string board;
      cin >> board;
      listAvailable(board);
      return 0;
}
