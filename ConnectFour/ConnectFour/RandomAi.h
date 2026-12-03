#pragma once
#include "AiPlayer.h"
/**
 * @brief Implements an AI player that chooses moves randomly.
 *
 * This class inherits from AiPlayer and provides its own implementation
 * of the functions required by the base class.
 *
 * It gets all the valid moves available on the current board and
 * randomly selects one of them. It does not evaluate the board,
 * plan ahead or use a difficulty level to decide which move is best.
 *
 * If there are no valid moves available, it returns -1 to indicate
 * that no move can be made.
 */
class RandomAi : public AiPlayer
{
public:
	/**
	 * @brief Creates a RandomAi player and assigns its piece.
	 *
	 * Passes the AI player's piece to the AiPlayer constructor,
	 * which also determines the opponent's piece.
	 *
	 * @param t_myPiece The character representing the AI player's piece (X or O).
	 */
	RandomAi(char t_myPiece) : AiPlayer(t_myPiece)
	{

	}
	/**
	 * @brief Sets the difficulty level of the AI.
	 *
	 * This AI does not use difficulty settings because it selects
	 * its moves randomly rather than evaluating how good they are.
	 * The parameter is therefore not used.
	 *
	 * @param t_difficulty The requested difficulty level (not used by this AI).
	 */
	void SetDifficulty(int t_difficulty) override
	{
		// This Ai picks moves at random so it doesnt need a difficulty
	}
	/**
	 * @brief Selects a random valid column for the AI's next move.
	 *
	 * Gets a list of all valid moves from the current board.
	 * If the list is empty, the function returns -1 because there
	 * are no available moves.
	 *
	 * Otherwise, it generates a random index within the list and
	 * returns the column stored at that index.
	 *
	 * @param t_board A copy of the current board used to find valid moves.
	 * @return The randomly selected valid column index, or -1 if no moves are available.
	 */
	int ChooseMove(Board t_board) override
	{
		std::vector<int> moves = t_board.GetValidMoves();

		if (moves.empty())
		{
			return -1;
		}

		int randomIndex = GetRandomValue(0, (int)moves.size() - 1);
		return moves[randomIndex];
	}
};