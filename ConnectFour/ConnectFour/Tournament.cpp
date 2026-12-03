#include "Tournament.h"
#include <iostream>
#include <ctime>
#include "raylib.h"
#include "RandomAi.h"
#include <chrono>
#include <vector>
#include "MonteCarloAi.h"
#include "MiniMaxAi.h"
#include <string>
#include <cmath>
#include <fstream>

const int AI_RANDOM = 0;
const int AI_MINIMAX = 1;
const int AI_MCTS = 2;

/**
 * @brief A function used to create an instance of one of the Ai algorithms
 * 
 * @param t_type Specifies the Ai you want to create (AI_MINIMAX, AI_MCTS, AI_RANDOM) 
 * @param t_setting Specifies the difficulty setting for the chosen algorithm (Depth for minimax, iterations for MCTS, random ignores)
 * @param t_piece Specifies which piece (Red or Yellow) you want the algorithm to play
 * @return Returns a pointer to the newly created ai
 */
AiPlayer* CreateAi(int t_type, int t_setting, char t_piece)
{
	AiPlayer* ai;

	if (t_type == AI_MINIMAX)
	{
		ai = new MiniMaxAi(t_piece);
	}
	else if (t_type == AI_MCTS)
	{
		ai = new MonteCarloAi(t_piece);
	}
	else
	{
		ai = new RandomAi(t_piece);
	}

	ai->SetDifficulty(t_setting);
	return ai;
}

/**
 * @brief Used to query the string name of an Ai, used for printing when displaying results
 * @param t_type The type of Ai you are getting the string name for
 * @return Returns a string of the Ai algorithms name (Minimax, MCTS, Random)
 */
const char* GetAiName(int t_type)
{
	if (t_type == AI_MINIMAX)
	{
		return "Minimax";
	}
	else if (t_type == AI_MCTS)
	{
		return "MCTS";
	}
	return "Random";
}

/**
 * @brief The struct which holds all the information needed to print out a results file
 */
struct GameResult
{
	char winner; ///< For keeping track of the winner
	int totalMoves; ///< How many moves the entire game took to complete
	double redAiTotalMs; ///< Total time the red player Ai spent thinking
	int redAiMoves; ///< Total Moves made by Red
	double yellowAiTotalMs; ///< Total time the yellow player spent thinking
	int yellowAiMoves; ///< Total moves made by Yellow
	bool illegalMove; ///< This should always be false unless theres something wrong with our algorithms! Becomes true if one of the Ai tries to place a piece in a full column
};

/**
 * @brief Plays out a single game between 2 chosen Ai. Updates the results struct as it runs.  Also keeps track of how long the Ai thought about its moves
 * @param t_red Which Ai is playing the red pieces
 * @param t_yellow  Which Ai is playing the yellow pieces
 * @param t_randomOpeningMoves The number of random opening moves that should be played before the Ai take over, without this they often play the same games repeatedly
 * @return Returns the updated GameResult stuct with the results of that game
 */
GameResult PlayGame(AiPlayer* t_red, AiPlayer* t_yellow, int t_randomOpeningMoves)
{
	GameResult results = {};
	Board board;
	char currentPlayer = 'X';

	while (board.GetWinner() == ' ')
	{
		int column;

		if (board.GetMoveCount() < t_randomOpeningMoves)
		{
			std::vector<int> moves = board.GetValidMoves();
			column = moves[GetRandomValue(0, (int)moves.size() - 1)];
		}
		else
		{
			AiPlayer* currentAi = t_yellow;
			if (currentPlayer == 'X')
			{
				currentAi = t_red;
			}
			// Start the clock
			auto startTime = std::chrono::steady_clock::now();
			column = currentAi->ChooseMove(board);
			// Stop the clock
			auto endTime = std::chrono::steady_clock::now();
			// Note the time taken
			double ms = std::chrono::duration<double, std::milli>(endTime - startTime).count();

			if (currentPlayer == 'X')
			{
				results.redAiTotalMs += ms;
				results.redAiMoves++;
			}
			else
			{
				results.yellowAiTotalMs += ms;
				results.yellowAiMoves++;
			}
		}

		// All going well this never runs, but if it does, the Ai that made the illegal move loses 
		if (column < 0 || column >= board.GetCols() || board.IsColumnFull(column))
		{
			results.illegalMove = true;
			if (currentPlayer == 'X')
			{
				results.winner = 'O';
			}
			else
			{
				results.winner = 'X';
			}
			results.totalMoves = board.GetMoveCount();
			return results;
		}

		board.MakeMove(column, currentPlayer);

		if (currentPlayer == 'X')
		{
			currentPlayer = 'O';
		}
		else
		{
			currentPlayer = 'X';
		}
	}

	results.winner = board.GetWinner();
	results.totalMoves = board.GetMoveCount();
	return results;
}
/**
 * @brief Runs a set of games between 2 Ai with a specified number of games in the match.
 * Switches sides after each game to remove the advantage of going first
 * Two copies of each Ai are created, one for each colour that Ai will play
 * Each games results are written into one row of a CSV file for export to excel as well as being printed to the console
 * Calculates the 95% confidence margin to give measure of how reliable the results are, calculated as 1.96 * sqrt(p(1-p) / n) where p is the score and n is the number of games
 * @param t_name The name of the experiment being run
 * @param t_typeA  The algortihm that will play as Ai A
 * @param t_settingA The Setting used for Ai A, depth for minimax, iterations for MCTS
 * @param t_typeB  The algorithm that will play as Ai B
 * @param t_settingB The Setting used for Ai B, depth for minimax, iterations for MCTS
 * @param t_numOfGames The number of games that will be played in this match
 * @param t_randomOpeningMoves The number of random opening moves to be played before the Ai take over
 * @param t_csv The CSV file that the results will be written to
 * 
 * @note Scores are calculated from A's point of view so its key to make whatever Ai you want to test be A
 */
void RunMatch(std::string t_name, int t_typeA, int t_settingA, int t_typeB, int t_settingB, int t_numOfGames, int t_randomOpeningMoves, std::ofstream& t_csv)
{
	AiPlayer* aAsRed = CreateAi(t_typeA, t_settingA, 'X');
	AiPlayer* aAsYellow = CreateAi(t_typeA, t_settingA, 'O');
	AiPlayer* bAsRed = CreateAi(t_typeB, t_settingB, 'X');
	AiPlayer* bAsYellow = CreateAi(t_typeB, t_settingB, 'O');

	int aWins = 0; 
	int bWins = 0;
	int draws = 0;

	std::cout << "\n" << t_name << ": " << GetAiName(t_typeA) << " " << t_settingA << " vs " << GetAiName(t_typeB) << " " << t_settingB << " (" << t_numOfGames << " games)\n";

	for (int game = 0; game < t_numOfGames; game++)
	{
		bool aIsRed = (game % 2 == 0);

		GameResult results;

		if (aIsRed)
		{
			results = PlayGame(aAsRed, bAsYellow, t_randomOpeningMoves);
		}
		else
		{
			results = PlayGame(bAsRed, aAsYellow, t_randomOpeningMoves);
		}

		char aPiece = 'O';
		if (aIsRed)
		{
			aPiece = 'X';
		}

		// Count results from A's POV, 1 = win, 0.5 = draw, 0 = loss
		double scoreForA;

		if (results.winner == 'D')
		{
			scoreForA = 0.5;
			draws++;
		}
		else if (results.winner == aPiece)
		{
			scoreForA = 1.0;
			aWins++;
		}
		else
		{
			scoreForA = 0.0;
			bWins++;
		}

		double redAvgMs = 0;
		if (results.redAiMoves > 0)
		{
			redAvgMs = results.redAiTotalMs / results.redAiMoves;
		}

		double yellowAvgMs = 0;
		if (results.yellowAiMoves > 0)
		{
			yellowAvgMs = results.yellowAiTotalMs / results.yellowAiMoves;
		}

		std::string aColour = "Yellow";
		if (aIsRed)
		{
			aColour = "Red";
		}

		std::string illegal = "no";
		if (results.illegalMove)
		{
			illegal = "yes";
		}

		// Write one row for this game same order as the header is crucial!
		t_csv << t_name << ","
			<< game + 1 << ","
			<< GetAiName(t_typeA) << "," << t_settingA << ","
			<< GetAiName(t_typeB) << "," << t_settingB << ","
			<< aColour << ","
			<< results.winner << ","
			<< scoreForA << ","
			<< results.totalMoves << ","
			<< redAvgMs << ","
			<< yellowAvgMs << ","
			<< illegal << "\n";
		// Prints after 10 games have been played, just a check to make sure the experiment is still running
		if ((game + 1) % 10 == 0)
		{
			std::cout << "  " << game + 1 << "/" << t_numOfGames << " games played\r" << std::flush;
		}
	}
	std::cout << "\n";

	double score = (aWins + 0.5 * draws) / t_numOfGames;
	double margin = 1.96 * std::sqrt(score * (1.0 - score) / t_numOfGames);

	std::cout << "  A wins: " << aWins << "  B wins: " << bWins << "  Draws: " << draws << "\n";
	std::cout << "  Score for A: " << score * 100 << "% (+/- " << margin * 100 << "%)\n";

	delete aAsRed;
	delete aAsYellow;
	delete bAsRed;
	delete bAsYellow;
}
/**
 * @brief Runs a set of Ai vs Ai experiments without opening a game window and prints the results into a CSV file
 * Sets its own seed for randmom as it doesnt use the same code as the main game
 * Started by providing --tournament as a command line argument when running the game exe from the terminal
 * Creates the CSV file used for writing the reults to
 * Runs 200 games per experiment
 */
void RunTournament()
{
	std::cout << "Tournament Mode\n";

	// The main game sets its own random seed but we need another one here because the tournament doesnt run the same code
	unsigned int seed = (unsigned int)time(nullptr);
	SetRandomSeed(seed);
	// Useful to note what seed produces what results so we can reproduce odd games
	std::cout << "Random Seed: " << seed << "\n";

	std::ofstream csv("results.csv");
	if (!csv.is_open())
	{
		std::cout << "Could not open results.csv\n";
		return;
	}
	csv << "Experiment,game,aiA,settingA,aiB,settingB,aColour,winner,scoreForA,totalMoves,redAvgMs,yellowAvgMs,illegalMove\n";

	// Experiments
	const int GAMES = 200; // Games per whole match, 200 gives a confidence of about +/- 7%

	//// 1. Baseline of each Ai vs an Ai that only plays random moves
	//RunMatch("Baseline vs Random", AI_MCTS, 1000, AI_RANDOM, 0, GAMES, 2, csv);
	//RunMatch("Baseline vs Random", AI_MINIMAX, 4, AI_RANDOM, 0, GAMES, 2, csv);

	//// 2. MCTS at different iteration levels vs MCTS fixed at 1000, does more thinking improve results?
	//int iterations[] = { 100,500,1000,2000,5000,10000 };
	//for (int i = 0; i < 6; i++)
	//{
	//	RunMatch("MCTS variable iterations vs MCTS Fixed", AI_MCTS, iterations[i], AI_MCTS, 1000, GAMES, 2, csv);
	//}

	// 3. MiniMax at different depth levels vs MCTS fixed at 1000 iterations
	for (int depth = 1; depth <= 6; depth++)
	{
		RunMatch("Minimax adjacent depths", AI_MINIMAX, 4, AI_MINIMAX, 6, GAMES, 2, csv);
	}

	//// 4. Head to head: MCTS at 1000 vs 5000 iterations against MiniMax at depth levels 2, 4  and 6
	//int mctsSettings[] = { 1000, 5000 };
	//int minimaxDepths[] = { 2, 4, 6 };
	//for (int m = 0; m < 2; m++)
	//{
	//	for (int d = 0; d < 3; d++)
	//	{
	//		RunMatch("4 Head to head", AI_MCTS, mctsSettings[m], AI_MINIMAX, minimaxDepths[d], GAMES, 2, csv);
	//	}
	//}


	std::cout << "\nDone. Results saved to results.csv\n";
}