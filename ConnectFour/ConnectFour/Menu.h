#pragma once
#include "raylib.h"
#include "AiPlayer.h"

// Game modes
const int TWO_PLAYERS = 0;
const int PLAYER_VS_AI = 1;
const int AI_VS_AI = 2;

// Difficulties
const int EASY = 0;
const int HARD = 1;

// AI types
const int MINIMAX = 0;
const int MONTE_CARLO = 1;
/**
 * @brief Controls the game's main menu and manages the player's selections.
 *
 * This class displays the menu screens that allow players to choose
 * how they want to play Gravity Shift Connect 4.
 *
 * The menu guides the player through different selection screens:
 * - Choosing the game mode: two players, player versus AI, or AI versus AI.
 * - Choosing the AI difficulty: easy or hard.
 * - Choosing the AI algorithm: Minimax or Monte Carlo.
 *
 * It stores the selected game settings and uses them to create the
 * appropriate AI player when the game starts.
 */
class Menu
{
private:
	/**
	 * @brief Stores which menu screen is currently being displayed.
	 *
	 * The value determines which selection options are shown:
	 * 0 = Choose game mode.
	 * 1 = Choose AI difficulty.
	 * 2 = Choose AI algorithm.
	 * 3 = Menu finished and ready to start the game.
	 */
	int m_screen;  // 0 = pick game mode, 1 = pick difficulty, 2 = pick AI type, 3 = menu is finished
	/**
	 * @brief Stores the selected game mode.
	 *
	 * Determines whether the game is played by two human players,
	 * one human against an AI, or two AI players against each other.
	 */
	int m_gameMode;   // TWO_PLAYERS, PLAYER_VS_AI or AI_VS_AI
	/**
	 * @brief Stores the selected AI difficulty level.
	 *
	 * Determines how difficult the AI should be when choosing its moves.
	 */
	int m_difficulty; // EASY or HARD
	/**
	 * @brief Stores the selected AI algorithm.
	 *
	 * Determines whether the game uses the Minimax or Monte Carlo
	 * algorithm when creating an AI player.
	 */
	int m_aiType;     // MINIMAX or MONTE_CARLO
	/**
	 * @brief Draws a menu button and checks whether it has been clicked.
	 *
	 * Creates a rectangular button at the given screen position.
	 * Changes its colour when the mouse is hovering over it and
	 * displays the supplied text in the centre of the button.
	 *
	 * Checks whether the left mouse button is pressed while the
	 * cursor is over the button.
	 *
	 * @param t_text The text displayed inside the button.
	 * @param t_x The horizontal position of the button.
	 * @param t_y The vertical position of the button.
	 * @return True if the button is clicked, otherwise false.
	 */
	bool DrawMenuButton(const char* t_text, int t_x, int t_y); 

public:
	/**
	 * @brief Creates the menu and initialises its default settings.
	 *
	 * Calls Reset() to set the menu to its first screen and assign
	 * the default game mode, difficulty and AI algorithm.
	 */
	Menu();
	/**
	 * @brief Resets the menu to its initial state.
	 *
	 * Returns the menu to the game mode selection screen and resets
	 * the selected settings to their default values:
	 * two-player mode, easy difficulty and Minimax AI.
	 */
	void Reset();         
	/**
	 * @brief Updates the menu and draws the currently active screen.
	 *
	 * Displays the game title and the options for the current menu screen.
	 * Checks for button clicks and updates the selected game mode,
	 * AI difficulty or AI algorithm.
	 *
	 * Moves between the selection screens depending on the player's
	 * choices. Once all required selections have been made, the menu
	 * is marked as finished.
	 */
	void UpdateAndDraw(); 
	/**
	 * @brief Checks whether the player has finished the menu selections.
	 *
	 * Checks whether m_screen has reached 3, which indicates that
	 * the menu selection process is complete and the game can start.
	 *
	 * @return True if the menu is finished, otherwise false.
	 */
	bool IsFinished() { return m_screen == 3; }
	/**
	 * @brief Gets the game mode selected by the player.
	 *
	 * Returns the stored game mode so other parts of the game can
	 * determine whether to start a two-player, player-versus-AI
	 * or AI-versus-AI game.
	 *
	 * @return The selected game mode: TWO_PLAYERS, PLAYER_VS_AI or AI_VS_AI.
	 */
	int GetGameMode() { return m_gameMode; }
	/**
	 * @brief Creates an AI player using the selected algorithm and difficulty.
	 *
	 * Checks the selected AI type and creates either a MiniMaxAi
	 * or MonteCarloAi object. It then applies the selected difficulty
	 * by setting the search depth for Minimax or the number of
	 * simulations for Monte Carlo.
	 *
	 * The AI is assigned the piece passed into the function.
	 *
	 * @param t_piece The character representing the piece assigned to the AI (X or O).
	 * @return A pointer to the newly created AI player.
	 */
	AiPlayer* CreateAi(char t_piece); 
};