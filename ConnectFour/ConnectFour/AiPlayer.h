#pragma once
#include "Board.h"

/**
 * @brief Provides the base functionality shared by all AI players.
 *
 * This is an abstract base class used by different AI player types.
 * It stores the AI's piece and the opponent's piece so that derived
 * AI classes can identify which pieces belong to each player.
 *
 * It also declares virtual functions that derived classes must
 * implement to choose a move and set the AI difficulty.
 */
class AiPlayer
{
protected:
	char m_myPiece;///< Stores the character representing the AI player's piece (X or O).
	char m_opponentPiece; ///< Stores the character representing the opponent's piece (X or O).

public:

public:
	/**
	 * @brief Creates an AI player and assigns its pieces.
	 *
	 * Stores the piece assigned to the AI player. It then determines
	 * the opponent's piece by assigning O if the AI uses X, or X
	 * if the AI uses O.
	 *
	 * @param t_myPiece The character representing the AI player's piece (X or O).
	 */
	AiPlayer(char t_myPiece)
	{
		m_myPiece = t_myPiece;

		if (m_myPiece == 'X')
		{
			m_opponentPiece = 'O';
		}
		else
		{
			m_opponentPiece = 'X';
		}
	}
	/**
	 * @brief Virtual destructor for the AI player base class.
	 *
	 * Allows derived AI classes to be safely destroyed through
	 * a pointer to the AiPlayer base class.
	 */
	virtual ~AiPlayer() {}
	/**
	 * @brief Determines which column the AI should place its piece in.
	 *
	 * This is a pure virtual function, meaning each derived AI class
	 * must provide its own implementation for choosing a move.
	 *
	 * @param board A copy of the current game board used to evaluate possible moves.
	 * @return The column index selected by the AI.
	 */
	virtual int ChooseMove(Board board) = 0;
	/**
	 * @brief Sets the difficulty level of the AI player.
	 *
	 * This is a pure virtual function that must be implemented
	 * by derived AI classes to control their difficulty settings.
	 *
	 * @param t_difficulty The difficulty level to assign to the AI.
	 */
	virtual void SetDifficulty(int t_difficulty) = 0;
};

