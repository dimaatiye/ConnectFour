// BoardAnimation.cpp
#include "raylib.h"
#include "BoardAnimation.h"
#include "Constants.h"
#include <cmath>

namespace
{
	const float FALL_TIME = 3500.0f; // pixels per second squared, higher = faster drops
	const float ROTATE_TIME = 0.8f;   // How long the rotation animation takes
	const float STAGE_PAUSE = 0.25f;  // A short pause between animation stages

	float CellCenterX(int t_col, int t_cols)//Calculates the center of a cell in the x direction based on the column and number of columns
	{
		//gets the left edge of the board, then calculates the distnce from left to selected colum, then moves it to the centre of the cell
		return (float)(GetBoardLeft(t_cols) + t_col * CELL_SIZE + CELL_SIZE / 2);
	}

	float CellCenterY(int t_row)//Calculates the vertical centre position (Y) of a particular cell.
	{
		//The Y position where the board starts.then calculates the distance from the top to the selected row, then moves it to the centre of the cell
		return (float)(BOARD_TOP + t_row * CELL_SIZE + CELL_SIZE / 2);
	}

	float PieceRadius()//Calculates the radius (size) of the circular game pieces.
	{
		return (float)(CELL_SIZE / 2 - 12); 
	}

	Color PieceColour(char t_piece)
	{
		if (t_piece == 'X')
		{
			return RED;
		}
		return YELLOW;
	}

	float DropStartY()//starting pos of the drop animation, just above the board
	{
		return (float)(BOARD_TOP - CELL_SIZE / 2); 
	}

	// How far something has fallen after t seconds
	float FallDistance(float t_seconds)
	{//This function uses a physics formula to calculate the distance travelled by an object when it accelerates while falling.
		return 0.5f * FALL_TIME * t_seconds * t_seconds;
		//d = (1 /2)at ^ 2
			
	}

	//it calculates the time needed to fall a certain distance.
	float FallTime(float t_distance)
	{
		return std::sqrt(2.0f * t_distance / FALL_TIME);
		//formula :t = sqrt(2d/a)
	}
}

BoardAnimation::BoardAnimation()//initialise the animation var when the object is created.
{
	m_stage = STAGE_NONE;//No animation is currently playing.
	m_timer = 0;//The animation timer starts at zero.
	m_duration = 0;//No animation duration has been calculated yet.
	m_column = 0;//The column where the piece will be dropped is set to zero.
	m_landRow = 0;//The row where the piece will land is set to zero.
	m_piece = ' ';//The piece to be dropped is set to a space character, indicating no piece.
	m_hasShift = false;//No gravity shift will occur after the drop animation.
}

//Prepares everything needed to animate a player's move.
void BoardAnimation::Start(const Board& t_boardBeforeMove, int t_column, char t_piece)
{
	m_before = t_boardBeforeMove;//the board before the player makes a move
	m_column = t_column;//the column the player has chosen to drop their piece into
	m_piece = t_piece;//the piece the player is dropping (either 'X' or 'O')

	
	m_afterDrop = m_before;//create a copy
	m_afterDrop.PlacePiece(t_column, t_piece);//place the piece

	// Find the row the piece lands on
	m_landRow = m_before.GetRows() - 1;
	//check if the current cell is occupied, if it is, move up one row until an empty cell is found
	while (m_landRow >= 0 && m_before.GetCell(m_landRow, t_column) != ' ')
	{
		m_landRow--;
	}

	// Same rule as Board::MakeMove, shift on every 4th move unless the drop already won
	m_hasShift = ((m_before.GetMoveCount() + 1) % 4 == 0) && !m_afterDrop.CheckWin(t_piece);

	//Creates another copy of the board after the player's piece has been placed.
	m_afterRotate = m_afterDrop;
	if (m_hasShift)
	{
		m_afterRotate.RotateClockwise();
	}

	BeginStage(STAGE_DROP);//Start the drop animation stage.
}

void BoardAnimation::Stop()
{
	m_stage = STAGE_NONE;
}

bool BoardAnimation::IsPlaying() const
{
	return m_stage != STAGE_NONE;
}

void BoardAnimation::BeginStage(Stage t_stage)
{
	m_stage = t_stage;
	m_timer = 0;

	if (t_stage == STAGE_DROP)
	{
		//Calculate how long the player's piece takes to fall.
		m_duration = FallTime(CellCenterY(m_landRow) - DropStartY());
	}
	else if (t_stage == STAGE_ROTATE)
	{//Wait briefly, then rotate the board.
		m_duration = STAGE_PAUSE + ROTATE_TIME;
	}
	else if (t_stage == STAGE_GRAVITY_SHIFT)
	{//1. Wait briefly, then allow the pieces to fall into their new positions.
		m_duration = STAGE_PAUSE + FallTime(GetLongestFall());
	}
}

float BoardAnimation::GetLongestFall()
{
	int rows = m_afterRotate.GetRows();
	int cols = m_afterRotate.GetCols();
	int most = 0;//Stores the largest number of rows that a piece needs to fall.

	for (int col = 0; col < cols; col++)
	{
		int writeRow = rows - 1;
		for (int row = rows - 1; row >= 0; row--)
		{
			if (m_afterRotate.GetCell(row, col) != ' ')
			{
				if (writeRow - row > most)
				{
					most = writeRow - row;
				}
				writeRow--;
			}
		}
	}
	return (float)(most * CELL_SIZE);
}

void BoardAnimation::Update()
{
	if (m_stage == STAGE_NONE)
	{
		return;
	}

	m_timer += GetFrameTime();
	if (m_timer < m_duration)//checks whether the timer is still smaller than the duration of the current stage
	{
		return;
	}

	// The falling-piece stage has finished? The move requires a board rotation?
	if (m_stage == STAGE_DROP && m_hasShift)
	{
		BeginStage(STAGE_ROTATE);
	}
	//If the board rotation has finished, we start the gravity shift stage
	else if (m_stage == STAGE_ROTATE)
	{
		BeginStage(STAGE_GRAVITY_SHIFT);
	}
	//If neither condition applies, the animation is finished.
	else
	{
		m_stage = STAGE_NONE;
	}
}

void BoardAnimation::Draw()
{
	if (m_stage == STAGE_DROP)
	{
		DrawDrop();
	}
	else if (m_stage == STAGE_ROTATE)
	{
		DrawRotate();
	}
	else if (m_stage == STAGE_GRAVITY_SHIFT)
	{
		DrawGravityShift();
	}
}

void BoardAnimation::DrawDrop()
{
	m_before.DrawBoard();//draws the original board 

	float startY = DropStartY();//get the starting pos
	float endY = CellCenterY(m_landRow); //get the landing pos
	float y = startY + FallDistance(m_timer);//calculate the current pos based on how long the piece has been falling
	if (y > endY)
	{
		y = endY;
	}
	DrawCircle((int)CellCenterX(m_column, m_before.GetCols()), (int)y, PieceRadius(), PieceColour(m_piece));
}

void BoardAnimation::DrawRotate()
{
	// Progress 0 to 1, with a small pause at the start and a smooth ease in/out
	float t = (m_timer - STAGE_PAUSE) / ROTATE_TIME;
	if (t < 0) t = 0;
	if (t > 1) t = 1;
	t = t * t * (3.0f - 2.0f * t);

	int rows = m_afterDrop.GetRows();
	int cols = m_afterDrop.GetCols();

	// Centre of the board before the flip, and where the centre of the flipped board sits
	Vector2 startCentre = { GetBoardLeft(cols) + cols * CELL_SIZE / 2.0f, BOARD_TOP + rows * CELL_SIZE / 2.0f };
	Vector2 endCentre = { GetBoardLeft(rows) + rows * CELL_SIZE / 2.0f, BOARD_TOP + cols * CELL_SIZE / 2.0f };

	// A rotating camera spins everything drawn inside it
	Camera2D camera = { 0 };
	camera.target = startCentre;
	//This moves the camera's screen position from the original board centre to the new board centre.
	camera.offset = { startCentre.x + (endCentre.x - startCentre.x) * t,
					  startCentre.y + (endCentre.y - startCentre.y) * t };
	camera.rotation = 90.0f * t; // positive = clockwise
	camera.zoom = 1.0f;

	//draw the board using the cam
	BeginMode2D(camera);//activate the camera
	m_afterDrop.DrawBoard();//draw the board after the piece has been dropped
	EndMode2D();//deactivate the camera
}

void BoardAnimation::DrawGravityShift()
{
	int rows = m_afterRotate.GetRows();
	int cols = m_afterRotate.GetCols();
	int left = GetBoardLeft(cols);

	// Empty board first
	DrawRectangle(left, BOARD_TOP, cols * CELL_SIZE, rows * CELL_SIZE, BLUE);
	//draw the black circle in every cell
	for (int row = 0; row < rows; row++)
	{
		for (int col = 0; col < cols; col++)
		{

			DrawCircle((int)CellCenterX(col, cols), (int)CellCenterY(row), PieceRadius(), BLACK);
		}
	}

	float t = m_timer - STAGE_PAUSE;
	if (t < 0) t = 0;

	// Each piece falls to the row ApplyGravityShift will put it on
	for (int col = 0; col < cols; col++)
	{
		int writeRow = rows - 1;
		for (int row = rows - 1; row >= 0; row--)
		{
			char piece = m_afterRotate.GetCell(row, col);
			if (piece == ' ')
			{
				continue;
			}

			float startY = CellCenterY(row);
			float endY = CellCenterY(writeRow);
			float y = startY + FallDistance(t);
			if (y > endY)
			{
				y = endY;
			}

			DrawCircle((int)CellCenterX(col, cols), (int)y, PieceRadius(), PieceColour(piece));
			writeRow--;
		}
	}
}