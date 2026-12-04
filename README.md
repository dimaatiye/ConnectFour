Edge Cases:

1. If 0 or any number below 0 is passed to MCTS for its number of iterations, it crashes.
   The fix is to add a guard in the SetDifficulty() function in MonteCarloAi.cpp, line 9
   The guard is simply: if (t_difficulty < 1) t_difficulty = 1
   While this only really matters for tournament mode, its a possible crash source all the same.

2. If -1 is passed to MakeMove() it places a piece in column 6, because the board is 7x7 in memory this wouldn't be visible
   The fix is to place a guard in Board::MakeMove in Board.cpp, line 184
   The guard is if (col < 0 || col >= m_cols) return.
   This doesn't make a difference at this point but it does assume we had gotten the rest of the code which calls MakeMove() correct.
   
3. Because the board rotates after every 4 moves, the player who goes second always has an advantage. They can connect 4 as a result
   of the gravity shift where player 1 never gets this direct opportunity. A fix would be to make the be to gravity shift after an
   odd number of moves. Each player would get the advantage every other time. We didn't apply this though as its a direct contradiction
   of the rules we were set in the project brief. Setting it to an odd number does have one tradeoff though, the player who gets to
   make the first move will also get to make the first pre gravity shift move. These two advantages together would be huge so this is a
   tricky problem to solve. Having gravity shift counter alternate between 4 and 3 moves could solve this meaning player 2 gets the
   first gravity shift move, then player one, then player 2 and so on. This would create its own problem though as pre gravity shift
   moves become more valuable when there are more pieces to take advantage of on the board. Tricky indeed.

   We already had many guards in place to stop the common edge cases, some examples:

On line 113 of main.cpp, we have if (!gameOver && selectedColumn != -1 && selectedColumn < board.GetCols() && !board.IsColumnFull(selectedColumn))
This prevents a few things at once, the game wont continue in cases where a player has won or the game is a draw. You cant place a piec
if the selected column is full or if you pick a column that is currently outside the bounds of the game.

On line 129 of Tournament.cpp there is if (column < 0 || column >= board.GetCols() || board.IsColumnFull(column)) results.illegalMove = true;
This was a guard put in place to see if when playing a tournament with many games, either Ai made an illegal move. 
A small check that quickly shows that there might be an error somewhere in the code. Thankfully across 4000+ games this didn't trigger once.


As part of Phase 4, Polishing the Frontend, we added animations to improve the visual presentation of the game. This included animations for pieces dropping into the board, the board rotating, and the gravity shift. These animations make the gameplay feel smoother and help players understand what is happening when the board changes.

We also added code commentary using Doxygen. This involved adding clear explanations to our header files, including descriptions of classes, their purpose, and what each function does. This makes the code easier to understand, follow and maintain, especially for anyone looking at the project for the first time
