# N-Puzzle Solver — A\* Search Algorithm in C

A console-based N-Puzzle Solver implemented in C using the A\* search algorithm. The program solves both the 8-puzzle (3x3) and 15-puzzle (4x4) by finding the optimal path from an initial state to a goal state.

## Features

* Supports 8-puzzle and 15-puzzle configurations
* Two heuristic functions to choose from:

  * Tiles Out-of-Place
  * Manhattan Distance
* 7 predefined test scenarios
* Custom initial and goal state input
* Prints full solution path with move directions (UP, DOWN, LEFT, RIGHT)
* Displays G, H, and F values at each step
* Tracks selected states, total moves, and tree height

## How to Run

Open the project in Visual Studio and press the green Run button, or test it online at onlinegdb.com by pasting the code and selecting C as the language.

## How It Works

The solver uses the A\* search algorithm with a linked-list based open and closed list. At each step it expands the node with the lowest F value (F = G + H) and generates all possible moves by sliding the blank tile. Nodes already in the closed list are marked as visited and skipped. The solution path is printed once the goal state is reached.

## Course

CE368: Data Structures — American University of the Middle East (AUM)

