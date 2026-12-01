#include <iostream>
#include <conio.h>
#include <windows.h>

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
        {{' ',' ',' ',' '},   // I
         {' ',' ',' ',' '},
         {'I','I','I','I'},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},   // J
         {'J',' ',' ',' '},
         {'J','J','J',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},   // L
         {' ',' ','L',' '},
         {'L','L','L',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},   // O
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},   // S
         {' ','S','S',' '},
         {'S','S',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},   // T
         {' ','T',' ',' '},
         {'T','T','T',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},   // Z
         {'Z','Z',' ',' '},
         {' ','Z','Z',' '},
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
private:
    void setColor(int c){ SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c); }
    void gotoxy(int px, int py){
        COORD p = {(SHORT)px, (SHORT)py};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), p);
    }
    int colorOf(char c){
        switch (c){
            case 'I': return 11;   // cyan
            case 'O': return 14;   // vang
            case 'T': return 13;   // tim
            case 'S': return 10;   // xanh la
            case 'Z': return 12;   // do
            case 'J': return 9;    // xanh duong
            case 'L': return 6;    // cam
        }
        return 7;
    }
    void drawCell(char c){
        if (c == '#')      { setColor(0x70); cout << "  "; }              // tuong
        else if (c == ' ') { setColor(8);    cout << " ."; }              // o trong (luoi mo)
        else               { setColor(colorOf(c) << 4); cout << "  "; }   // khoi co mau
    }
    void drawNext(int i, const Blocks* next){
        setColor(7);
        if (i == 0) cout << "   NEXT";
        else if (i == 1 || i == 6) cout << "   +--------+";
        else if (i >= 2 && i <= 5 && next != NULL){
            cout << "   |";
            for (int j = 0; j < 4; j++){
                char c = next->at(i-2, j);
                setColor(c == ' ' ? 7 : colorOf(c) << 4);
                cout << "  ";
            }
            setColor(7);
            cout << "|";
        }
    }
public:
    void hideCursor(){
        CONSOLE_CURSOR_INFO ci = {1, FALSE};
        SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
    }
    void draw(const Board& board, const Blocks* next, int score, int lines);
    void drawGameOver();
};
void Renderer::draw(const Board& board, const Blocks* next, int score, int lines){
    gotoxy(0, 0);   // ve de len cho cu thay cho system("cls") -> het nhap nhay

    for (int i = 0 ; i < H ; i++){
        for (int j = 0 ; j < W ; j++) drawCell(board.get(i,j));
        drawNext(i, next);
        setColor(7);
        cout << endl;
    }
}
void Renderer::drawGameOver(){
    const char* msg[] = {
        "+----------------+",
        "|   GAME  OVER   |",
        "+----------------+",
        "|  Press any key |",
        "+----------------+"
    };
    setColor(0x4F);   // chu trang tren nen do
    for (int i = 0; i < 5; i++){
        gotoxy(6, H/2 - 2 + i);
        cout << msg[i];
    }
    setColor(7);
    gotoxy(0, H + 1);
}

// ===================== Game: dieu khien tro choi =====================
class Game {
private:
    Board board;
    Renderer renderer;
    Blocks* cur;
    Blocks* nxt;   // khoi tiep theo
    int x, y;
    int speed;
    bool quit;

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
    nxt = newBlock(rand()%7);
    spawn();
}
Game::~Game(){
    delete cur;
    delete nxt;
}
void Game::spawn(){
    x = 5; y = 0;
    delete cur;
    cur = nxt;
    nxt = newBlock(rand()%7);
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
    renderer.drawGameOver();   // khung GAME OVER do giua ban co
    getch();
}
void Game::run(){
    renderer.hideCursor();
    while (!quit){
        board.erase(*cur, x, y);
        handleInput();
        if (quit) break;
        if (board.canMove(*cur, x, y, 0, 1)) y++;
        else lockBlock();
        if (quit) break;
        board.put(*cur, x, y);
        renderer.draw(board, nxt, 0, 0);
        Sleep(speed);
    }
}

int main()
{
    Game game;
    game.run();
    return 0;
}
