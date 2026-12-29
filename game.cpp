// Tic Tac Toe - C++ and raylib
// Ubuntu/WSL: g++ game.cpp -o game -I/usr/local/include -L/usr/local/lib -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
// Run: ./game

#include "raylib.h"

char board[3][3];
char turn,result;          // A space means play continues. D means draw.
char history[3];       // Result of each round k liye
int moves,roundNumber;
int scoreX,scoreO,draws;
int highScore=0;
int level=0;            // 0 = two players, 1 = easy, 2 = medium, 3 = hard
int screen=0;        // 0 = menu, 1 = board, 2 = results
bool quitGame=false;

void ResetBoard()
{
    for(int row=0;row<3;row++)             //this prepares an empty board for new round
        for(int col=0;col<3;col++)       //it is called in start game below
            board[row][col]=' ';

    turn='X';
    result=' ';
    moves=0;
}

void StartMatch(int choice)
{
    level=choice;     //for new match
    scoreX=0;
    scoreO=0;
    draws=0;
    roundNumber=1;
    ResetBoard();
    screen=1;
}

bool HasWon(char player)
{   //it contains winning logic
    for(int i=0;i<3;i++)    
    {
        // Row i
        if(board[i][0]==player && board[i][1]==player && board[i][2]==player)
            return true;

        // Column i
        if(board[0][i]==player && board[1][i]==player && board[2][i]==player)
            return true;
    }

    // The two diagonals
    if(board[0][0]==player && board[1][1]==player && board[2][2]==player)
        return true;
    if(board[0][2]==player && board[1][1]==player && board[2][0]==player)
        return true;

    return false;
}

void PlaceMove(int row,int col)
{  
    if(board[row][col]!=' ' || result!=' ') return;//check whether round is already ended

    board[row][col]=turn;
    moves++;

    // Check for a win first. The ninth move can also win!
    if(HasWon(turn))
    {
        result=turn;
        if(turn=='X') scoreX++; //for win
        else scoreO++;
    }
    else if(moves==9)
    {   
        result='D';   //for draw
        draws++;
    }
    else
    {
        if(turn=='X') turn='O';
        else turn='X';
        return; // The round is still going.
    }

    history[roundNumber-1]=result;  //roundno. start from 1 while array index from 0
    if(roundNumber==3)              
    {
        if(scoreX>highScore) highScore=scoreX;
        if(level==0 && scoreO>highScore) highScore=scoreO;
    }
}

// On Hard, look for a square where 'player' could win in one move.
bool TryMove(char player)
{
    for(int row=0;row<3;row++)
    {                                 //computer uses this move to test
        for(int col=0;col<3;col++)
        {
            if(board[row][col]==' ')
            {
                board[row][col]=player;
                bool wins=HasWon(player);
                board[row][col]=' '; // Undo the test before making a real move.

                if(wins)
                {
                    PlaceMove(row,col); // It is still O's turn, even when blocking X.
                    return true;
                }
            }
        }
    }
    return false;
}

void ComputerMove()
{
    if(level==3)
    {
        if(TryMove('O')) return; // Win if possible.
        if(TryMove('X')) return; // Otherwise block X.
    }

    if(level>=2 && board[1][1]==' ')
    {
        PlaceMove(1,1);
        return;
    }

    // Easy uses this directly. A running round always has an empty square.
    int row,col;
    do
    {
        row=GetRandomValue(0,2);
        col=GetRandomValue(0,2);
    }
    while(board[row][col]!=' ');
    PlaceMove(row,col);
}

// Board position in pixels, measured from the top left of the window.
const int LEFT=45;
const int TOP=140;
const int CELL=150;

void HumanMove()
{
    if(!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return;

    int x=GetMouseX()-LEFT;
    int y=GetMouseY()-TOP;
    if(x<0 || y<0 || x>=3*CELL || y>=3*CELL) return;//check boundaries for mouse click

    // Integer division turns pixel positions into row and column numbers.
    PlaceMove(y/CELL,x/CELL);
}

// Everything below this point draws the screens and handles the buttons.
const Color NAVY={17,27,46,255};
const Color TILE={36,52,78,255};
const Color MINT={86,225,191,255};

void CenterText(const char text[],int y,int size,Color color)
{ //displays text in center
    int x=(540-MeasureText(text,size))/2;
    DrawText(text,x,y,size,color);
}

bool Button(int x,int y,int width,const char text[])
{
    int mx=GetMouseX();   //draws a button, detects mouse hovering and clicking
    int my=GetMouseY();
    bool hover=mx>=x && mx<x+width && my>=y && my<y+50;

    if(hover) DrawRectangle(x,y,width,50,MINT);
    else DrawRectangle(x,y,width,50,RAYWHITE);

    int gap=(width-MeasureText(text,20))/2;
    DrawText(text,x+gap,y+15,20,NAVY);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void DrawMenu()
{
    CenterText("TIC TAC TOE",60,60,MINT);
    CenterText("3 rounds per match",138,20,LIGHTGRAY);

    if(Button(95,208,350,"Two players")) StartMatch(0);

    CenterText("PLAY THE COMPUTER",305,20,GOLD);
    if(Button(95,345,350,"Easy")) StartMatch(1);
    if(Button(95,410,350,"Medium")) StartMatch(2);
    if(Button(95,475,350,"Hard")) StartMatch(3);

    if(Button(95,570,350,"Exit")) quitGame=true;
    CenterText(TextFormat("High score: %d",highScore),650,20,LIGHTGRAY);
}

void DrawGame()
{
    DrawText(TextFormat("Round %d / 3",roundNumber),45,26,20,RAYWHITE);
    if(level==0) DrawText("Two players",350,26,20,LIGHTGRAY);
    else DrawText("Computer: O",350,26,20,LIGHTGRAY);

    CenterText(TextFormat("X: %d      Draws: %d      O: %d",scoreX,draws,scoreO),60,20,LIGHTGRAY);
    if(result==' ') CenterText(TextFormat("Turn: %c",turn),95,30,RAYWHITE);
    else if(result=='D') CenterText("Draw!",95,30,GOLD);
    else CenterText(TextFormat("%c wins!",result),95,30,MINT);

    for(int row=0;row<3;row++)
    {
        for(int col=0;col<3;col++)
        {
            int x=LEFT+col*CELL;
            int y=TOP+row*CELL;
            DrawRectangle(x+3,y+3,CELL-6,CELL-6,TILE);

            if(board[row][col]=='X')
                DrawText("X",x+(CELL-MeasureText("X",100))/2,y+25,100,MINT);
            if(board[row][col]=='O')
                DrawText("O",x+(CELL-MeasureText("O",100))/2,y+25,100,GOLD);
        }
    }

    if(Button(45,620,140,"Restart")) StartMatch(level);
    if(Button(200,620,140,"Menu")) screen=0;

    if(result!=' ')
    {
        if(roundNumber<3)
        {
            if(Button(355,620,140,"Next"))
            {
                roundNumber++;
                ResetBoard();
            }
        }
        else if(Button(355,620,140,"Results")) screen=2;
    }
}

void DrawResults()
{
    CenterText("FINAL SCORE",60,50,RAYWHITE);
    CenterText(TextFormat("X: %d      Draws: %d      O: %d",scoreX,draws,scoreO),145,24,GOLD);

    for(int i=0;i<3;i++)
    {
        int y=220+i*45;
        if(history[i]=='D') CenterText(TextFormat("Round %d: Draw",i+1),y,20,LIGHTGRAY);
        else CenterText(TextFormat("Round %d: %c wins",i+1,history[i]),y,20,LIGHTGRAY);
    }

    if(scoreX>scoreO) CenterText("X wins the match!",385,30,MINT);
    else if(scoreO>scoreX && level!=0) CenterText("Computer wins!",385,30,GOLD);
    else if(scoreO>scoreX) CenterText("O wins the match!",385,30,GOLD);
    else CenterText("Match tied!",385,30,RAYWHITE);

    CenterText(TextFormat("High score: %d",highScore),450,20,LIGHTGRAY);
    if(Button(95,525,350,"Play again")) StartMatch(level);
    if(Button(95,590,350,"Menu")) screen=0;
}

int main()
{
    InitWindow(540,700,"Tic Tac Toe");
    SetTargetFPS(60);

    while(!WindowShouldClose() && !quitGame)
    {
        if(screen==1 && result==' ')
        {
            if(level!=0 && turn=='O') ComputerMove();
            else HumanMove();
        }

        BeginDrawing();
        ClearBackground(NAVY BLUE);
        if(screen==0) DrawMenu();
        else if(screen==1) DrawGame();
        else DrawResults();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
