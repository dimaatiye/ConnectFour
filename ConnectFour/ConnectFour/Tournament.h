#pragma once

/**
 * @brief A function used to create an instance of one of the Ai algorithms
 *
 * @param t_type Specifies the Ai you want to create (AI_MINIMAX, AI_MCTS, AI_RANDOM)
 * @param t_setting Specifies the difficulty setting for the chosen algorithm (Depth for minimax, iterations for MCTS, random ignores)
 * @param t_piece Specifies which piece (Red or Yellow) you want the algorithm to play
 * @return Returns a pointer to the newly created ai
 */
void RunTournament();