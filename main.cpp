#include <iostream>
#include <conio.h>
#include <iomanip>
#include <cstring>

using namespace std;
#define H 20
#define W 15

// ===================== Blocks: mot khoi 4x4 =====================
// Lop co so. Moi loai khoi ke thua va tu quy dinh cach xoay (da hinh).
class Blocks {
protected:
    char shape[4][4];
    char bak[4][4];          // ban sao de hoan tac khi xoay khong duoc
    int  state, bakState;
    void load(const char* r0, const char* r1, const char* r2, const char* r3){
        const char* r[4] = {r0, r1, r2, r3};
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) shape[i][j] = r[i][j];
    }
    void turnRight(){        // quay ma tran 90 do thuan chieu kim dong ho
        char t[4][4];
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) t[j][3-i] = shape[i][j];
        memcpy(shape, t, sizeof shape);
    }
public:
    Blocks() : state(0), bakState(0) {}
    virtual ~Blocks() {}
    char at(int i, int j) const { return shape[i][j]; }
    virtual void rotate() { turnRight(); }      // mac dinh (T, J, L): 4 huong
    void save()    { memcpy(bak, shape, sizeof shape); bakState = state; }
    void restore() { memcpy(shape, bak, sizeof shape); state = bakState; }
};
class IBlock : public Blocks {
public:
    IBlock() { load("    ","IIII","    ","    "); }
    void rotate() {                              // chi co 2 trang thai: ngang <-> doc
        state = 1 - state;
        if (state) load(" I  "," I  "," I  "," I  ");
        else       load("    ","IIII","    ","    ");
    }
};
class OBlock : public Blocks {
public:
    OBlock() { load("    "," OO "," OO ","    "); }
    void rotate() {}                             // khoi vuong: xoay khong doi
};
class TBlock : public Blocks { public: TBlock() { load("    "," T  ","TTT ","    "); } };
class SBlock : public Blocks {
public:
    SBlock() { load("    "," SS ","SS  ","    "); }
    void rotate() {
        state = 1 - state;
        if (state) load("    ","S   ","SS  "," S  ");
        else       load("    "," SS ","SS  ","    ");
    }
};
class ZBlock : public Blocks {
public:
    ZBlock() { load("    ","ZZ  "," ZZ ","    "); }
    void rotate() {
        state = 1 - state;
        if (state) load("    "," Z  ","ZZ  ","Z   ");
        else       load("    ","ZZ  "," ZZ ","    ");
    }
};
class JBlock : public Blocks { public: JBlock() { load("    ","J   ","JJJ ","    "); } };
class LBlock : public Blocks { public: LBlock() { load("    ","  L ","LLL ","    "); } };

Blocks* newBlock(int t){
    switch (t){
        case 0:  return new IBlock();
        case 1:  return new OBlock();
        case 2:  return new TBlock();
        case 3:  return new SBlock();
        case 4:  return new ZBlock();
        case 5:  return new JBlock();
        default: return new LBlock();
    }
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
    void rotateBlock();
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
        if (c == 224 || c == 0){          // phim mui ten -> doi sang W A S D
            c = getch();
            if (c == 75) c = 'a';         // trai
            else if (c == 77) c = 'd';    // phai
            else if (c == 80) c = 's';    // xuong nhanh
            else if (c == 72) c = 'w';    // len = xoay
        }
        if (c >= 'A' && c <= 'Z') c += 32;   // cho phep CapsLock
        if (c == 'a' && board.canMove(*cur, x, y, -1, 0)) x--;
        if (c == 'd' && board.canMove(*cur, x, y,  1, 0)) x++;
        if (c == 's' && board.canMove(*cur, x, y,  0, 1)) y++;
        if (c == 'w') rotateBlock();
        if (c == 'p') pauseGame();
        if (c == 'q') quit = true;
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

void Game::rotateBlock(){
    cur->save();
    cur->rotate();                                        // da hinh: moi loai khoi tu xoay
    if (!board.canMove(*cur, x, y, 0, 0)) cur->restore(); // dung tuong / khoi khac thi hoan lai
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
