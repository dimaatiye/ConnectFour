#pragma once
#include "AiPlayer.h"
#include <vector>

/**
 * @brief Implements an AI player that uses the Minimax algorithm to choose moves.
 *
 * This class inherits from AiPlayer and uses the Minimax algorithm to
 * search through possible moves and determine which move gives the AI
 * the best chance of winning.
 *
 * The algorithm works by exploring different possible board states.
 * The AI acts as the MAX player and tries to find the move with the
 * highest score, while the opponent acts as the MIN player and tries
 * to find moves that produce the lowest score for the AI.
 *
 * Each possible move is tested on a copy of the current board so that
 * the original game board is not changed while the AI is thinking.
 *
 * The class evaluates groups of four connected cells horizontally,
 * vertically and diagonally. It gives positive scores to opportunities
 * for the AI and negative scores to opportunities for the opponent.
 * Winning moves receive a very high positive score, while losing moves
 * receive a very high negative score.
 *
 * The search depth controls how many moves ahead the AI explores.
 * A greater depth allows the AI to consider more future moves, but
 * also increases the amount of searching required.
 *
 * Alpha-Beta Pruning is used to avoid exploring branches that cannot
 * improve the result. This reduces unnecessary calculations while
 * keeping the result of the Minimax search the same.
 */
class MiniMaxAi : public AiPlayer
{
private:
	/**
	 * @brief Stores how many moves ahead the Minimax algorithm searches.
	 *
	 * The maximum depth determines when the algorithm stops exploring
	 * future moves and evaluates the current board instead.
	 * A higher depth allows the AI to look further ahead when deciding
	 * which move to make.
	 */
	int m_maxDepth; // This is what difficulty will change
	/**
	 * @brief Finds all columns where the AI can legally place a piece.
	 *
	 * Loops through every column on the supplied board and checks
	 * whether it is full. Columns that are not full are added to a
	 * vector of available moves.
	 *
	 * This prevents the AI from testing moves in columns where no
	 * additional pieces can be placed.
	 *
	 * @param t_board A copy of the current board used to check which columns are available.
	 * @return A vector containing the column indexes of all available moves.
	 */
	std::vector<int> GetAvailableMoves(Board t_board);

	/**
	 * @brief Evaluates the overall strength of a board for the AI.
	 *
	 * Loops through every cell on the board and checks groups of
	 * four connected cells in all four directions:
	 * - Horizontal.
	 * - Vertical.
	 * - Diagonal downwards to the right.
	 * - Diagonal upwards to the right.
	 *
	 * Each group of four is passed to EvaluateWindow(), which calculates
	 * its score based on how many AI pieces or opponent pieces it contains.
	 * All the individual scores are added together to produce an overall
	 * evaluation score for the board.
	 *
	 * Positive scores represent favourable opportunities for the AI,
	 * while negative scores represent favourable opportunities for
	 * the opponent.
	 *
	 * @param t_board A copy of the board that needs to be evaluated.
	 * @return The total evaluation score for the board.
	 */
	int EvaluationBoard(Board t_board);// This will evaluate the board and return a score based on how good it is for the AI

	/**
	 * @brief Evaluates a group of four connected cells on the board.
	 *
	 * Checks four cells in a specific direction and counts how many
	 * contain the AI's piece and how many contain the opponent's piece.
	 *
	 * If both players have pieces in the same group of four, the group
	 * receives a score of zero because neither player can complete
	 * a four-piece connection within that group.
	 *
	 * Otherwise, the score depends on the number of pieces belonging
	 * to each player:
	 * - Three AI pieces receive a score of 100.
	 * - Two AI pieces receive a score of 10.
	 * - One AI piece receives a score of 1.
	 * - Three opponent pieces receive a score of -100.
	 * - Two opponent pieces receive a score of -10.
	 * - One opponent piece receives a score of -1.
	 *
	 * These scores help the AI recognise potential winning opportunities
	 * and situations where the opponent may be close to winning.
	 *
	 * @param t_board A copy of the board containing the group being evaluated.
	 * @param row The starting row of the group of four cells.
	 * @param col The starting column of the group of four cells.
	 * @param rowDir The direction to move between cells vertically.
	 * @param colDir The direction to move between cells horizontally.
	 * @return The evaluation score for the group of four cells.
	 */
	int EvaluateWindow(Board t_board, int row, int col, int rowDir, int colDir);// This will evaluate a window of 4 pieces and return a score based on how good it is for the AI
	/**
	 * @brief Searches possible future moves using the Minimax algorithm.
	 *
	 * Recursively explores possible moves by creating copies of the board
	 * and placing a piece in each available column.
	 *
	 * When it is the AI's turn (MAX), the algorithm tries to find the
	 * highest possible score. When it is the opponent's turn (MIN),
	 * it assumes the opponent will choose the move that produces the
	 * lowest score for the AI.
	 *
	 * The search stops when a player wins, the board becomes full,
	 * or the maximum search depth is reached. If the maximum depth
	 * is reached, the board is evaluated using EvaluationBoard().
	 *
	 * Alpha-Beta Pruning is used to stop searching branches when they
	 * cannot produce a better result than one already found.
	 * Alpha stores the best score MAX can guarantee, while beta stores
	 * the best score MIN can guarantee. When beta becomes less than
	 * or equal to alpha, the remaining moves in that branch are skipped.
	 *
	 * @param t_board A copy of the current board being explored.
	 * @param t_depth The current depth of the search, representing how many moves ahead have been explored.
	 * @param t_maxTurn Indicates whether it is MAX's turn (true) or MIN's turn (false).
	 * @param alpha The highest score MAX can currently guarantee.
	 * @param beta The lowest score MIN can currently guarantee.
	 * @return The best evaluation score found for the current board state.
	 */
	int MiniMax(Board t_board, int t_depth, bool t_maxTurn, int alpha, int beta);
	/**
	 * @brief Counts how many search branches have been skipped through Alpha-Beta Pruning.
	 *
	 * Increases whenever the Minimax algorithm reaches a pruning condition
	 * and stops exploring the remaining moves in that branch.
	 */
	int m_prunedBranches = 0;
public:
	/**
	 * @brief Creates a Minimax AI player and assigns its initial search depth.
	 *
	 * Passes the AI player's piece to the AiPlayer constructor, which
	 * also determines the opponent's piece.
	 *
	 * The initial maximum search depth is set to 2. This value can
	 * later be changed using SetDifficulty().
	 *
	 * @param t_myPiece The character representing the AI player's piece (X or O).
	 */
	MiniMaxAi(char t_myPiece) : AiPlayer(t_myPiece)
	{
		m_maxDepth = 2;
	}
	/**
	 * @brief Sets how many moves ahead the Minimax algorithm should search.
	 *
	 * Updates the maximum search depth used by the algorithm.
	 * A higher value allows the AI to explore more future moves
	 * before evaluating a board, which can improve its decisions
	 * but also increases the amount of calculations required.
	 *
	 * @param t_difficulty The maximum search depth to assign to the AI.
	 */
	void SetDifficulty(int t_difficulty) override;
	/**
	 * @brief Chooses the best available column using the Minimax algorithm.
	 *
	 * Gets all available moves and tests each one by placing the AI's
	 * piece on a separate copy of the current board.
	 *
	 * For each possible move, it starts a Minimax search to explore
	 * the opponent's possible responses and future moves. The returned
	 * score is compared with the best score found so far.
	 *
	 * The column that produces the highest score is stored as the
	 * best move. Once all available moves have been checked, the
	 * function returns the selected column.
	 *
	 * @param t_board A copy of the current game board used to evaluate possible moves.
	 * @return The column index of the move with the highest evaluation score, or -1 if no move is available.
	 */
	int ChooseMove(Board t_board) override;
};

