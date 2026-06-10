#ifndef ticTacToe_header
#define ticTacToe_header 1

#include <vector>
#include <string>
#include <memory>
#include <queue>

using namespace std;

class Cell{
private:
    char val;
public:
    Cell();
    int put(char x);
    char get();
};

enum class GameState{
    Ready,
    Winner,
    Draw
};

class Player{
private:
    string name;
    char symbol;
public:
    Player(string name_, char symbol_);
    string getName();
    char getSymbol();
};

class HandleGameState;
 
class Board{
    private:
    GameState gameState;
    unique_ptr<HandleGameState> handleGameState;
    int sizeOfBoard;
    public:
    vector<vector<Cell>> cell;
    Board(int n);
    GameState getGameState();
    int getSizeOfBoard();
    void printBoard();
    bool handleMove(Player *, int x_coordinate, int y_coordinate);
    void updateGameState(Player *);
};

class HandleGameState{
    public:
    virtual bool handleRequest(Board & board, Player & player, int x_coordinate, int y_coordinate) = 0;
    virtual ~HandleGameState() = default;
};

class HandleReadyGameState:public HandleGameState{
    bool handleRequest(Board & board, Player & player, int x_coordinate, int y_coordinate) override ;
};

class HandleWinnerGameState: public HandleGameState{
    public:
    bool handleRequest(Board & , Player & , int , int ) override ;
};
 
class HandleDrawGameState: public HandleGameState{
    public:
    bool handleRequest(Board & , Player & , int , int ) override ;
};

class Game{
    private:
    Board board;
    int noOfPlayers;
    Player * currPlayer;
    public:
    queue<Player *> players;
    Game(int sizeOfBoard);
    void startGame();
};

#endif
