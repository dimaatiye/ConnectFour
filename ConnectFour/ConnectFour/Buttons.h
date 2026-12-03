#pragma once
#include "raylib.h"

/**
 * @brief Handles the drawing and mouse interaction of the column buttons.
 *
 * This class creates a button above each column of the Connect 4 board.
 * Each button displays the word "Drop" and allows the player to select
 * which column they want to place their piece in.
 *
 * The button positions and sizes are calculated using the board's
 * position and cell dimensions. Mouse input is checked to determine
 * whether the player has clicked on one of the buttons.
 */
class Buttons
{

private:
    /**
     * @brief Calculates the position and size of a button for a specific column.
     *
     * Uses the board's left position, column index and cell size to
     * calculate the button's rectangle. The button is given a small
     * horizontal gap so it does not fill the entire width of the column.
     *
     * @param index The index of the column where the button is located.
     * @param cols The total number of columns on the board.
     * @return A Rectangle containing the button's position, width and height.
     */
	Rectangle GetButtonRect(int index, int cols);
public:
    /**
     * @brief Draws a Drop button above every column of the board.
     *
     * Loops through all the columns, calculates each button's position
     * and draws a white rectangle with the word "Drop" centred inside it.
     *
     * @param cols The total number of columns on the board.
     */
	void DrawButton(int cols);
    /**
    * @brief Checks whether the player has clicked on a column button.
    *
    * Checks for a left mouse button press and gets the mouse position.
    * It then checks each button to see whether the mouse position is
    * inside its rectangle.
    *
    * If a button is clicked, the function returns its column index.
    * If no button is clicked, or the left mouse button was not pressed,
    * it returns -1.
    *
    * @param cols The total number of columns on the board.
    * @return The index of the clicked column, or -1 if no button was clicked.
    */
	int CheckButtonClick(int cols);
};

