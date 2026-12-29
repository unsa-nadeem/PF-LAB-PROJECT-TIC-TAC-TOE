# Tic-Tac-Toe in C++

Play a three-round match against a friend on the same computer or challenge the computer on Easy, Medium or Hard. We built the game with **C++** and **raylib** for our Programming Fundamentals Lab at the Institute of Space Technology.

**Team members (CS 07 B)**  
Nawazish Ali, Unsa Nadeem and Hadia Saleem

## Screenshots
![alt text](image.png)


## How to play

1. Select **Two players** to share the board, or choose a difficulty to play as **X** against the computer (**O**).
2. **X** starts each round. Left-click an empty square on the 3 × 3 board. Get three marks in a row, column or diagonal to win one point.
3. Click **Next** after rounds one and two. A draw gives neither player a point.
4. After round three, click **Results** to see each round’s outcome and the final score. The player with more wins takes the match. Equal scores mean a tie.

**Restart** resets the whole match. **Play again** starts another match in the same mode. The game keeps the best human score until you close the window.

## Computer difficulty

| Level | How the computer chooses a move |
| --- | --- |
| Easy | Picks a random empty square. |
| Medium | Takes the centre if it is free. Otherwise, picks a random empty square. |
| Hard | Takes an immediate win if possible. Otherwise, blocks your next winning move. If neither applies, it follows the Medium strategy. |

## Build and run

Install **g++** and [raylib](https://www.raylib.com/) for your platform. Make sure your compiler can find `raylib.h` and the raylib library. Open a terminal in the folder containing `game.cpp`.



### Linux or Ubuntu on WSL with GUI support

```bash
g++ game.cpp -o game -I/usr/local/include -L/usr/local/lib -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./game
```
