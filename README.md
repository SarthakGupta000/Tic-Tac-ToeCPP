# Tic-Tac-Toe (C++)

A console-based Tic-Tac-Toe game where you play against an unbeatable AI powered by the **Minimax algorithm**.

## How to Build & Run

```bash
# Compile
g++ main.cpp -o tictactoe

# Run
./tictactoe
```

## How to Play

You are **O** (`-1`) and the AI is **X** (`1`). The game runs in your terminal. On each turn, enter your move as two space-separated numbers:

```
row column
```

Both `row` and `column` are **0-indexed** (valid values: `0`, `1`, or `2`). For example, entering `1 2` places your mark in the middle row, rightmost column.

The board displays as:
- `O` — your move
- `X` — AI move
- `-` — empty cell

The game ends when someone wins or all cells are filled (draw).

## Implementation

### Project Structure

| File | Purpose |
|------|---------|
| `main.cpp` | Game loop — initializes the board, handles player input, calls the AI, and prints results |
| `utils.hpp` | All core logic: board allocation/deallocation, board rendering, win detection, minimax AI, and AI move selection |
| `test.cpp` | Standalone test harness that exercises the AI move function |

### Board Representation

The game uses a dynamically allocated 3×3 grid (`int**`). Each cell holds one of three values:
- `1` — AI (X)
- `-1` — Human (O)
- `0` — Empty

### Win Detection (`checkWin`)

After every move, the board is evaluated by checking all 8 possible winning lines (3 rows, 3 columns, 2 diagonals). The function returns:
- `1` — AI wins
- `-1` — Human wins
- `0` — Draw (board full, no winner)
- `-2` — Game is still ongoing

### Under the Hood: The Minimax Algorithm

The AI uses the **Minimax algorithm**, a recursive decision-making algorithm commonly used in two-player zero-sum games.

#### How Minimax Works

1. **Simulate every possible move** from the current board state
2. **Recursively explore** the resulting game tree down to terminal states (win, loss, or draw)
3. **Score each terminal state**: `1` for AI win, `-1` for human win, `0` for draw
4. **Back up the scores** through the tree:
   - When it's the **AI's turn** (maximizing player), it picks the move with the **highest** score
   - When it's the **human's turn** (minimizing player), it picks the move with the **lowest** score
5. **Select the best move** — the one that leads to the highest guaranteed outcome

The `minimax()` function (`utils.hpp:143`) implements this by recursively placing marks on empty cells, evaluating the result, and undoing the move (backtracking) to try the next option.

#### How the AI Never Loses

Because the game tree of Tic-Tac-Toe is small (~255,168 possible games), the minimax algorithm can exhaustively evaluate every possible sequence of moves from any given position. This means the AI always selects the optimal move — the one that guarantees at least a draw against any opponent. It will:
- **Win** if the human makes a suboptimal move
- **Draw** if the human plays perfectly
- **Never lose**, because it will always block winning lines and capitalize on mistakes
