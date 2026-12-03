/**
* @file MonteCarloAi.h
* @brief An Ai that uses the Monte Carlo Tree Search algorithm to play Connect4
* 
*/

#pragma once
#include "AiPlayer.h"
#include <vector>
#include <cmath>
/**
 * @brief One position in the Monte Carlo search tree
 * 
 * Each node will store the board state after a move, whichever player made that move and how many wins were achieved by passing through this node for that player
 */
struct Node {
	Board board; ///< The game position at this node
	int move; ///< The column a piece was placed in to reach this node from its parent
	char playerWhoMoved; ///< Either X or O

	Node* parent; ///< This nodes parent node, the node this one was expanded from
	std::vector<Node*> children; ///< This nodes child nodes, one for each valid move from this position

	int visits; ///< Number of times this node has been visited
	int wins; ///< How many times this node led to a win for playerWhoMoved

	/**
	 * @brief Creates a new node with 0 visits and 0 wins
	 * @param t_board The board position after the move was made
	 * @param t_move The column the move was made in
	 * @param t_playerWhoMoved The player who made the move
	 * @param t_parent The parent of this node or nullptr if creating the root node
	 */
	Node(Board t_board, int t_move, char t_playerWhoMoved, Node* t_parent)
	{
		board = t_board;
		move = t_move;
		playerWhoMoved = t_playerWhoMoved;
		parent = t_parent;
		visits = 0;
		wins = 0;
	}
};

/**
 * @brief An Ai that choses moves using Monte Carlo Tree Search
 * 
 * Plays out n random games where n is the number of iterations
 * Builds a tree and keeps track of the most promising moves
 * 
 * Each iteration has 4 parts:
 * 1. Select(): This walks down the tree, picking the node with the highest UCT value, stops when it reaches a leaf node (node with no children)
 * 2. Expand(): Takes a leaf node and adds a child node to it for each possible valid move from that postion
 * 3. Simulate(): Plays random moves from the node returned by Expand() until the game ends
 * 4. BackPropagate(): Walks back up the tree updating the visits and wins count for every node back up to the root
 * 
 * After all iterations have completed, the ai then plays the move from whatever node was visited the most
 * More iterations increase the playing strength of the algorithm but also increases its thinking time
 */
class MonteCarloAi: public AiPlayer
{
private:
	int m_iterations; ///< The number of Select/Expand/Simulate/BackPropagate cycles the Ai uses per move
	double m_exploration; ///< The exploration constant C used in the UCT formula sqrt(2) is default
public:
	/**
	 * @brief Creates an instance of the MCTS, default values are 100 iterations and sqrt(2) for exploration constant
	 * @param t_myPiece The piece this ai will play (X for red, O for Yellow)
	 */
	MonteCarloAi(char t_myPiece) : AiPlayer(t_myPiece)
	{
		m_iterations = 100;
		m_exploration = std::sqrt(2.0);
	}
	/**
	 * @brief Sets how many iterations MCTS will run
	 * @param t_difficulty The number of iterations
	 */
	void SetDifficulty(int t_difficulty) override;
	/**
	 * @brief Runs the algorithm and picks a column to place a piece in
	 * 
	 * Builds a new tree with the given board an runs for m_iterations cycles
	 * Chooses the roots most visited child and then frees the tree from memory
	 * 
	 * @param t_board The current game board
	 * @return Returns the column chosen by the search or -1 if there are no vaild moves remaining
	 */
	int ChooseMove(Board t_board) override;

	/**
	 * @brief Calculates the Upper Confidence Bound for the node in the tree
	 * 
	 * UCT = wins / visits + C * sqrt(ln(parent visits) / visits) where C is the exploration constant set as sqrt(2)
	 * 
	 * Equations left side is exploitation and prefers moves that win more games
	 * Equations right side is exploration and prefers moves that havent been explored many times
	 * 
	 * @param t_node the node which UCT is to be calculated for 
	 * @return The UCT value or INFINITY if the node has never been visted, causes unvisted nodes to be visited first
	 */
	double CalculateUCT(Node* t_node); // Calculates the upper confidence bound for the tree search

	/**
	 * @brief This is the selection step of MCTS. Takes a node and walks down the tree till it reaches a frontier node
	 * 
	 * At each level of the tree, it moves to the child with the highest UCT value and stops at a node that has no children
	 * 
	 * @param t_node The node to start from 
	 * @return Returns the leaf node that was reached
	 */
	Node* Select(Node* t_node); // Start at the root and if it has children, work out their UCT and find the best, then explore that nodes children until the frontier is found

	/**
	 * @brief The expansion step of MCTS. Adds one child node for each valid move available from the leaf node provided
	 * 
	 * Each child gets a copy of the board with the vaild move made
	 * 
	 * @param t_node The leaf node that select returned
	 * @return Returns the first new child node created or the argument node in a case where the game is over at that node 
	 */
	Node* Expand(Node* t_node); // Starts at the frontier node found by Select(); makes a valid move then creates a new node with a board where that move has been made for each valid move

	/**
	 * @brief The Simulate step of MCTS. Plays random moves from a given node until a game over scenario is reached (Win or Draw)
	 * 
	 * Gravity shift still happens in the simulation
	 * 
	 * @param t_node The node to simulate from
	 * 
	 * @return Returns the result of the game over scenario, X or O for a win, D for draw 
	 */
	char Simulate(Node* t_node); // Takes a copy of a nodes board and keeps making random valid moves until the game ends, returns the winner

	/**
	 * @brief The back propagate step from MCTS. Walks back up the tree from the simulated node and updates visits and wins for each node till it reaches the tree root
	 * 
	 * Every node gets +1 to visits and +1 to wins if playerWhoMoved is the player who won in the simulation
	 * 
	 * @param t_node The node the simulation started from
	 * @param t_result The result returned by Simulate() 
	 */
	void BackPropagate(Node* t_node, char t_result); // Starting from the node the simulate function ran on, add one to visits, and one to wins if a player has won then move back up the tree node by node doing this for each 

	/**
	 * @brief  Frees a node and its children from memory
	 * 
	 * @param t_node The root of the tree to be deleted
	 */
	void DeleteTree(Node* t_node); // Free's all created nodes from memory

};

