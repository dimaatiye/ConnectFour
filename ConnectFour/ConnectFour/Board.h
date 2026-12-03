/**
* @file Board.h
* @brief The game board and rules for Gravity Shift Connect 4
*/

#pragma once
#include "raylib.h"
#include <vector>
/// The largest the can ever be in either direction, Board switches between 6x7 and 7x6 when a gravity shift occurs
const int MAX_SIZE = 7; // Max size a board can be in either dimension, switches when rotating the board

/**
 * @brief Stores the grid and applies the game rules and gravity shift
 * 
 * Board starts as 6 rows x 7 columns. Every 4th move it rotates 90 degrees clockwise and all pieces fall to the bottom
 * When the shift happens board becomes 7 rows x 6 columns
 * 
 * Cells are either 'X' for Red counters, 'O' for yellow Counters or ' ' when empty
 */
class Board
{

private:
	char m_grid[MAX_SIZE][MAX_SIZE]; ///< The cells, always 7x7 in memory but only m_rows and m_cols are actually used at any one time
	int m_rows; ///< The number of rows currently in use
	int m_cols; ///< The number of cols currently in use
	int m_moveCount; ///< Total moves made so far, this is used for triggering the gravity shift
	char m_winner; ///< ' ' while the game is running, 'X' or 'O' when a win is reached, 'D' when the game ends in a draw

public:
	/**
	 * @brief Cretaes an empty 6x7 board with no moves made and no winner assigned
	 */
	Board();

	/**
	 * @brief Draws the board and all of its pieces, centered on the screen
	 * Red pieces are 'X', Yellow are 'O' and black cirlces are empty spaces
	 * The left edge is recalculated from the number of columns so the board stays in the middle after a gravity shift
	 */
	void DrawBoard();

	/**
	 * @brief Drops a piece into the lowest empty space within a column
	 * 
	 * Does nothing if the column is full
	 * 
	 * @param column The column to drop the piece into, from col 0 to m_cols -1
	 * @param piece The piece to place, 'X' or 'O'
	 */
	void PlacePiece(int column, char piece);

	/**
	 * @brief Checks if there is avilable space in a column
	 * @param column The column to check
	 * @return returns True if the top space in the column is full
	 */
	bool IsColumnFull(int column);

	/**
	 * @brief Checks if a player has 4 pieces in a row anywhere on the board
	 * 
	 * Checks Horizontal, Vertical and Both diagonal directions
	 * @param piece The player to check, either 'X' or 'O'
	 * @return returns true if that player has 4 pieces in a row
	 */
	bool CheckWin(char piece);	

	/**
	 * @brief Rotates the board 90 degrees clockwise
	 * 
	 * The number of rows and columns are swapped, pieces keep their positions here and ApplyGravityShift() makes them fall into place
	 */
	void RotateClockwise();

	/**
	 * @brief Makes all pieces fall to the bottom of their columns, called right after RotateClockwise()
	 */
	void ApplyGravityShift();

	/**
	 * @brief Makes one move
	 * 
	 * Adds 1 to move count
	 * If that move causes a player to have 4 in a row, sets that as a win and the board doesnt rotate
	 * On every 4th move, the board rotates, applies gravity and checks for a win
	 * If both players get 4 in a row as a result of the gravity shift, the game is marked a draw
	 * Also marks game as a draw if the board is now full and neither player have 4 in a row
	 * 
	 * @param col The column the move is to be made in
	 * @param piece The player making the move either 'X' or 'O'
	 */
	void MakeMove(int col, char piece);

	/**
	 * @brief Checks if every column is full
	 * @return returns true if no pieces can be placed
	 */
	bool IsBoardFull();

	int GetRows() { return m_rows; } ///< @return Number of rows currently in use
	int GetCols() { return m_cols; } ///< @return Number of cols currently in use
	int GetMoveCount() { return m_moveCount; } ///< @return Total moves made so far
	char GetWinner() { return m_winner; } ///< @return ' ' if the game is still ongoin, 'X' or 'O' for a win and 'D' for a draw

	/**
	 * @brief Returns the contents of a cell
	 * @param row The row the cell is in (starts at 0)
	 * @param col The col the cell is in (starts at 0)
	 * @return returns 'X', 'O' or ' ' if the cell is empty
	 */
	char GetCell(int row, int col) { return m_grid[row][col]; }

	/**
	 * @brief  Get a list of every column a move can be made in
	 * 
	 * Used by both Ai to find their list of possible moves
	 * 
	 * @return returns the indexes of all columns that are not full or an empty vector if the game is over
	 */
	std::vector<int> GetValidMoves();

};

