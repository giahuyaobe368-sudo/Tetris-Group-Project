#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <ctime>

using namespace std;
#define H 20
#define W 15

// ===================== Blocks: mot khoi 4x4 =====================
class Blocks {
public:
    char shape[4][4];
    virtual ~Blocks() {}
    char at(int i, int j) const { return shape[i][j]; }
    virtual void rotate() {}            // TODO (Huy): xoay khoi
};

// Du lieu cac khoi (lay tu code cua thay)
const char SHAPES[][4][4] ={
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'I','I','I','I'},
         {' ',' ',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','T',' ',' '},
         {'T','T','T',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','S','S',' '},
         {'S','S',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'Z','Z',' ',' '},
         {' ','Z','Z',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'J',' ',' ',' '},
         {'J','J','J',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ',' ','L',' '},
         {'L','L','L',' '},
         {' ',' ',' ',' '}}
};

Blocks* newBlock(int t){
    Blocks* b = new Blocks();
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) b->shape[i][j] = SHAPES[t][i][j];
    return b;
}

// ===================== Board: ban co =====================
class Board {
private:
    char cell[H][W];
public:
    Board() { init(); }
    void init();
    char get(int i, int j) const { return cell[i][j]; }
    bool canMove(const Blocks& b, int x, int y, int dx, int dy) const;
    void put(const Blocks& b, int x, int y);
    void erase(const Blocks& b, int x, int y);
    int  removeLines();               // tra ve so dong da xoa
};
void Board::init(){
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++)
            if (i == 0 || i == H-1 || j ==0 || j == W-1) cell[i][j] = '#';
            else cell[i][j] = ' ';
}
bool Board::canMove(const Blocks& b, int x, int y, int dx, int dy) const {
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (b.at(i,j) != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W-1 || yt >= H-1 ) return false;
                if (cell[yt][xt] != ' ') return false;
            }
    return true;
}
void Board::put(const Blocks& b, int x, int y){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (b.at(i,j) != ' ')
                cell[y+i][x+j] = b.at(i,j);
}
void Board::erase(const Blocks& b, int x, int y){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (b.at(i,j) != ' ')
                cell[y+i][x+j] = ' ';
}
int Board::removeLines(){
    int cleared = 0;
    for (int i = H-2; i >= 1; i--){
        bool full = true;
        for (int j = 1; j < W-1; j++){
            if (cell[i][j] == ' '){
                full = false;
                break;
            }
        }

        if (full){
            for (int k = i; k > 1; k--)
                for (int j = 1; j < W-1; j++)
                    cell[k][j] = cell[k-1][j];

            for (int j = 1; j < W-1; j++)
                cell[1][j] = ' ';

            cleared++;
            i++;
        }
    }
    return cleared;
}

// ===================== Renderer: ve man hinh =====================
class Renderer {
public:
    void draw(const Board& board, const Blocks* next, int score, int lines);
};
void Renderer::draw(const Board& board, const Blocks* next, int score, int lines){
    system("cls");

    for (int i = 0 ; i < H ; i++, cout<<endl)
        for (int j = 0 ; j < W ; j++) cout<<board.get(i,j);
}

// ===================== Game: dieu khien tro choi =====================
class Game {
private:
    Board board;
    Renderer renderer;
    Blocks* cur;
    int x, y;
    int speed;
    bool quit;
    int score, lines, level;

    void spawn();
    void handleInput();
    void lockBlock();
    void onLinesCleared(int n);
    void gameOver();
public:
    Game();
    ~Game();
    void run();
};
Game::Game(){
    srand(time(0));
    cur = NULL;
    speed = 500;
    quit = false;
    score = 0; lines = 0; level = 1;
    spawn();
}
Game::~Game(){
    delete cur;
}
void Game::spawn(){
    x = 5; y = 0;
    delete cur;
    cur = newBlock(rand()%7);
    if (!board.canMove(*cur, x, y, 0, 0)){   // khoi moi khong con cho => thua
        gameOver();
        quit = true;
    }
}
void Game::handleInput(){
    if (kbhit()){
        char c = getch();
        if (c == 'a' && board.canMove(*cur, x, y, -1, 0)) x--;
        if (c == 'd' && board.canMove(*cur, x, y,  1, 0)) x++;
        if (c == 'x' && board.canMove(*cur, x, y,  0, 1)) y++;
        if (c == 'q') quit = true;
    }
}
void Game::lockBlock(){
    board.put(*cur, x, y);
    score += 10;
    onLinesCleared(board.removeLines());
    spawn();
}
void Game::onLinesCleared(int n){
    if (n <= 0) return;
    static const int pts[] = {0, 100, 300, 500, 800};
    score += pts[n] * level;
    lines += n;
    level = lines / 10 + 1;
    speed = 500 - (level - 1) * 40;
    if (speed < 100) speed = 100;
}
void Game::gameOver(){
    system("cls");
    cout << "GAME OVER - Score: " << score << "  Lines: " << lines << endl;
    getch();
}
void Game::run(){
    while (!quit){
        board.erase(*cur, x, y);
        handleInput();
        if (quit) break;
        if (board.canMove(*cur, x, y, 0, 1)) y++;
        else lockBlock();
        if (quit) break;
        board.put(*cur, x, y);
        renderer.draw(board, NULL, score, lines);
        _sleep(speed);
    }
}

int main()
{
    Game game;
    game.run();
    return 0;
}
