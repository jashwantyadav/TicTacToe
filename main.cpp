#include <iostream>
#include <ticTacToe.h>

Cell::Cell(){
    val = ' ';
}

int Cell::put(char x){
    if(val == ' '){
        val = x;
        return true;
    }
    else
        return false;
}

char Cell::get(){
    return val;
}


Player::Player(string name_, char symbol_):name(name_), symbol(symbol_){}

string Player::getName(){
    return name;
}

char Player::getSymbol(){
    return symbol;
}

bool HandleReadyGameState::handleRequest(Board & board, Player & player, int x_coordinate, int y_coordinate) {
    if(x_coordinate < 0 || x_coordinate >= board.getSizeOfBoard() || y_coordinate < 0 || y_coordinate >= board.getSizeOfBoard())
        return false;
    if(board.cell[x_coordinate][y_coordinate].get() != ' ')
        return false;
    board.cell[x_coordinate][y_coordinate].put(player.getSymbol());
    return true;
}

bool HandleWinnerGameState::handleRequest(Board & , Player & , int , int ) {
    return false;
}

bool HandleDrawGameState::handleRequest(Board & , Player & , int , int ) {
    return false;
}

 
Board::Board(int n):gameState(GameState::Ready), handleGameState(make_unique<HandleReadyGameState>()), sizeOfBoard(n){
    cell.resize(n,vector<Cell>(n));
}
 
GameState Board::getGameState(){
    return gameState;
}
 
int Board::getSizeOfBoard(){
    return sizeOfBoard;
}
 
void Board::printBoard(){
    for(auto & row:cell){
        for(auto & currCell:row){
            cout<<currCell.get()<<" | ";
        }
        cout<<"\n";
        for(int i=0;i<sizeOfBoard;i++){
            cout<<" _ ";
        }
        cout<<"\n";
    }
}
 
bool Board::handleMove(Player * player, int x_coordinate, int y_coordinate){
    if(handleGameState->handleRequest(*this, *player, x_coordinate, y_coordinate) == false){
        cout<<"Wrong move, try again\n";
        return false;
    }
    updateGameState(player);
    return true;
}
 
void Board::updateGameState(Player * player){
    int i=0,j=0, cnt =0;
    for(i=0;i<sizeOfBoard;i++){
        for(j=0;j<sizeOfBoard;j++){
            if(cell[i][j].get() != player->getSymbol())
                break;
        }
        if(j==sizeOfBoard){
            handleGameState = make_unique<HandleWinnerGameState>() ;
            gameState = GameState::Winner;
            return ;
        }
        for(j=0;j<sizeOfBoard;j++){
            if(cell[j][i].get() != player->getSymbol())
                break;
        }
        if(j==sizeOfBoard){
            handleGameState = make_unique<HandleWinnerGameState>() ;
            gameState = GameState::Winner;
            return ;
        }
    }
    for(i=0;i<sizeOfBoard;i++){
        if(cell[i][i].get() != player->getSymbol())
            break;
    }
    if(i==sizeOfBoard){
        handleGameState = make_unique<HandleWinnerGameState>();
        gameState = GameState::Winner;
        return ;
    }
    for(i=0;i<sizeOfBoard;i++){
        if(cell[i][sizeOfBoard-i-1].get() != player->getSymbol())
            break;
    }
    if(i==sizeOfBoard){
        handleGameState = make_unique<HandleWinnerGameState>();
        gameState = GameState::Winner;
        return ;
    }
    for(i=0;i<sizeOfBoard;i++){
        for(j=0;j<sizeOfBoard;j++){
            if(cell[i][j].get() == ' '){
                cnt++;
            }
        }
    }
    if(cnt == 0){
        handleGameState = make_unique<HandleDrawGameState>();
        gameState = GameState::Draw;
        return ;
    }
    handleGameState = make_unique<HandleReadyGameState>();
}

Game::Game(int sizeOfBoard):board(sizeOfBoard), currPlayer(nullptr){
    noOfPlayers = 2 ;
    players.push(new Player("Rohan", 'X'));
    players.push(new Player("Ravi", 'O'));
}

void Game::startGame(){
    while(board.getGameState() == GameState::Ready){
        board.printBoard();
        currPlayer = players.front();
        cout<<"Give input for the player "<<currPlayer->getName()<<"\n";
        int x,y;
        cin>>x>>y;
        x--;y--;
        if(board.handleMove(currPlayer, x,y) == true){
            players.pop();
            players.push(currPlayer);
        }
    }
    board.printBoard();
    if(board.getGameState() == GameState::Winner){
        cout<<"Player "<<currPlayer->getName()<<" won.\n";
    }else if(board.getGameState() == GameState::Draw){
        cout<<"Game got draw.\n";
    }
}

 
int main()
{
    std::cout<<"Hello World\n";
    Game game(3);
    game.startGame();
    return 0;
}
