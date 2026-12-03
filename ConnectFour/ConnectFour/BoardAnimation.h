#pragma once
#include "Board.h"

/**
 * @brief Manages the animations that happen when a player places a piece.
 *
 * This class controls three animation stages:
 * 1. The new piece falling into the selected column.
 * 2. The board rotating 90 degrees clockwise after every four moves.
 * 3. The pieces falling into their new positions after the board rotates.
 *
 * It stores different copies of the board so that the original board,
 * the board after the new piece is placed, and the rotated board
 * can be used during the different animation stages.
 */
class BoardAnimation
{
private:
	/**
	 * @brief Defines the different stages of the board animation.
	 *
	 * The animation moves between these stages depending on whether
	 * the board needs to rotate after the player's move.
	 */
	enum Stage {
		STAGE_NONE,   ///< No animation is playing.
		STAGE_DROP,  ///< Animates the new piece falling onto the board.
		STAGE_ROTATE,	 ///< Animates the board rotating clockwise.
		STAGE_GRAVITY_SHIFT, ///< Animates pieces falling into their new positions after the board has been rotated.
	};
		/**
	* @brief Starts a new animation stage.
	*
	* Sets the current stage, resets the animation timer and calculates
	* how long the selected stage should run.
	*
	* @param t_stage The animation stage that should begin.
	*/
	void BeginStage(Stage t_stage);
	/**
	  * @brief Finds the greatest distance that any piece needs to fall.
	  *
	  * Checks the board to determine how far pieces must move during
	  * the gravity shift animation. The longest distance is used to
	  * calculate the duration of this animation.
	  *
	  * @return The longest falling distance in pixels.
	  */
	float GetLongestFall();
	/**
	 * @brief Draws the new piece falling into the selected column.
	 *
	 * Displays the board before the new move and draws the player's
	 * piece moving down towards its calculated landing position.
	 */
	void DrawDrop();
	/**
	 * @brief Draws the board rotating clockwise.
	 *
	 * Uses a camera to gradually rotate the board from its original
	 * orientation to its new orientation over the animation duration.
	 */
	void DrawRotate();
	/**
	 * @brief Draws the pieces falling after the board rotates.
	 *
	 * Calculates the new positions of the pieces and animates them
	 * falling into their correct positions according to gravity.
	 */
	void DrawGravityShift();

	Stage m_stage;		 ///< Stores the animation stage that is currently running.
	float m_timer;		 ///< Tracks how much time has passed during the current animation stage.
	float m_duration;	 ///< Stores the total time allowed for the current animation stage.
	Board m_before;		 ///< Stores the board before the player places their new piece.
	Board m_afterDrop;	///< Stores a copy of the board after the new piece has been placed.
	Board m_afterRotate;///< Stores the board after its rows and columns have been rotated clockwise.
	int m_column;		 ///< Stores the column selected by the player for placing the new piece.
	int m_landRow;		///< Stores the row where the new piece will land in the selected column.
	char m_piece;		 ///< Stores the character representing the player's piece, such as X or O.
	bool m_hasShift;	///< Indicates whether the board needs to rotate and perform a gravity shift after the move.

public:
	/**
	 * @brief Creates a BoardAnimation object.
	 *
	 * Initialises the animation system so it is ready to handle
	 * the drop, rotation and gravity shift stages.
	 */
	BoardAnimation();
	/**
	 * @brief Prepares and starts the animation for a player's move.
	 *
	 * Saves the board before the move, creates a copy containing
	 * the newly placed piece, finds its landing position and checks
	 * whether the board needs to rotate after this move.
	 *
	 * If a rotation is required, it also prepares another board copy
	 * with the pieces arranged in their rotated positions.
	 *
	 * @param t_boardsBeforeMove The board state before the player's move.
	 * @param t_column The column selected by the player.
	 * @param t_piece The character representing the piece being placed.
	 */
	void Start(const Board& t_boardsBeforeMove, int t_column, char t_piece);
	/**
	 * @brief Stops the current animation.
	 *
	 * Resets the animation stage so that the class no longer
	 * reports an animation as playing.
	 */
	void Stop();
	/**
	 * @brief Updates the animation as the game runs.
	 *
	 * Updates the timer using the time between frames and checks
	 * whether the current animation stage has finished.
	 *
	 * When a stage finishes, it starts the next required stage
	 * or stops the animation if there are no more stages.
	 */
	void Update();
	 /**
	 * @brief Draws the current animation on the screen.
	 *
	 * Checks which animation stage is active and calls the
	 * corresponding drawing function.
	 */
	void Draw();
	/**
	 * @brief Checks whether the animation is currently running.
	 *
	 * @return True if an animation stage is active, otherwise false.
	 */
	bool IsPlaying() const;
};

