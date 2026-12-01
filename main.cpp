#include <iostream>
#include <conio.h>
#include <iomanip>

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
private:
    void drawPanel(int i, int score, int lines){
        switch (i){
            case 8:  cout << "   +---------------+"; break;
            case 9:  cout << "   | SCORE: " << left << setw(7) << score << "|"; break;
            case 10: cout << "   | LINES: " << left << setw(7) << lines << "|"; break;
            case 11: cout << "   +---------------+"; break;
            case 13: cout << "          +---+"; break;
            case 14: cout << "          | ^ |  XOAY"; break;
            case 15: cout << "      +---+---+---+"; break;
            case 16: cout << "      | < | v | > |"; break;
            case 17: cout << "      +---+---+---+  MUI TEN"; break;
            case 18: cout << "   [P] Pause   [Q] Quit"; break;
        }
    }
};
void Renderer::draw(const Board& board, const Blocks* next, int score, int lines){
    system("cls");

    for (int i = 0 ; i < H ; i++){
        for (int j = 0 ; j < W ; j++) cout<<board.get(i,j);
        drawPanel(i, score, lines);
        cout << endl;
    }
}

// ===================== Game: dieu khien tro choi =====================
class Game {
private:
    Board board;
    int score, lines;   // hien thi o khung ben phai (Minh se tinh)
    Renderer renderer;
    Blocks* cur;
    int x, y;
    int speed;
    bool quit;

    void spawn();
    void handleInput();
    void pauseGame();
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
    score = 0; lines = 0;
    speed = 500;
    quit = false;
    spawn();
}
Game::~Game(){
    delete cur;
}
void Game::spawn(){
    x = 5; y = 0;
    delete cur;
    cur = newBlock(rand()%7);
}
void Game::handleInput(){
    if (kbhit()){
        int c = getch();
        if (c == 224 || c == 0){          // phim mui ten
            c = getch();
            if (c == 75 && board.canMove(*cur, x, y, -1, 0)) x--;   // trai
            if (c == 77 && board.canMove(*cur, x, y,  1, 0)) x++;   // phai
            if (c == 80 && board.canMove(*cur, x, y,  0, 1)) y++;   // xuong nhanh
            // c == 72 (len) : xoay khoi -> cho ham xoay cua Huy
        }
        if (c == 'p' || c == 'P') pauseGame();
        if (c == 'q' || c == 'Q') quit = true;
    }
}
void Game::pauseGame(){
    cout << "  ** PAUSED - nhan P de tiep tuc **";
    while (true){
        int c = getch();
        if (c == 'p' || c == 'P') break;
    }
    cout << "\r                                      ";
}
void Game::lockBlock(){
    board.put(*cur, x, y);
    onLinesCleared(board.removeLines());
    spawn();
}
void Game::onLinesCleared(int n){
    for (int k = 0; k < n; k++){
        speed -= 50;
        if (speed < 100) speed = 100;
    }
}
void Game::gameOver(){
    system("cls");
    cout << "GAME OVER" << endl;
    // TODO (Minh): xu ly logic khi thua
    // TODO (Ngoc): thiet ke giao dien GAME OVER
}
void Game::run(){
    system("title TETRIS");
    system("mode con cols=56 lines=24");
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
