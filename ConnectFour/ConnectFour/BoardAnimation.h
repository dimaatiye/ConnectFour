#pragma once
#include "Board.h"
class BoardAnimation
{
private:
	enum Stage {
		STAGE_NONE,
		STAGE_DROP,
		STAGE_ROTATE,
		STAGE_GRAVITY_SHIFT,
	};
	void BeginStage(Stage t_stage);
	float GetLongestFall();
	void DrawDrop();
	void DrawRotate();
	void DrawGravityShift();

	Stage m_stage;
	float m_timer;
	float m_duration;
	Board m_before;
	Board m_afterDrop;
	Board m_afterRotate;
	int m_column;
	int m_landRow;
	char m_piece;
	bool m_hasShift;

public:
	BoardAnimation();

	void Start(const Board& t_boardsBeforeMove, int t_column, char t_piece);
	void Stop();
	void Update();
	void Draw();
	bool IsPlaying() const;
};

