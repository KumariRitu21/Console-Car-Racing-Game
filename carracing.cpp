#include<iostream>
#include<conio.h>
#include<windows.h>
#include<stdlib.h>
#include<time.h>

#define SCREEN_WIDTH 90
#define SCREEN_HEIGHT 26
#define WIN_WIDTH 70 

using namespace std;

//----------------------------------
HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
COORD CursorPosition;

void gotoxy(int x, int y){
    CursorPosition.X = x;
    CursorPosition.Y = y;
    SetConsoleCursorPosition(console, CursorPosition);
}

void setcursor(bool visible, DWORD size) {
    CONSOLE_CURSOR_INFO lpCursor;    
    lpCursor.bVisible = visible;
    lpCursor.dwSize = size;
    SetConsoleCursorInfo(console,&lpCursor);
}

//----------------------------------
// Car Class
class Car {
public:
    int pos;

    char shape[4][4] = {
        {' ','#','#',' '},
        {'#','#','#','#'},
        {' ','#','#',' '},
        {'#','#','#','#'}
    };

    Car() {
        pos = WIN_WIDTH / 2;
    }

    void draw() {
        for(int i=0;i<4;i++){
            for(int j=0;j<4;j++){
                gotoxy(j+pos, i+22);
                cout<<shape[i][j];
            }
        }
    }

    void erase() {
        for(int i=0;i<4;i++){
            for(int j=0;j<4;j++){
                gotoxy(j+pos, i+22);
                cout<<" ";
            }
        }
    }

    void moveLeft() {
         if(pos > 18) pos -= 4;
    }

    void moveRight() {
        if(pos < WIN_WIDTH-20) pos += 4;
    }
};

//----------------------------------
// Enemy Class
class Enemy {
public:
    int x, y;
    bool active;

    Enemy() {
        active = false;
        y = 1;
    }

    void generate() {
        x = 17 + rand()%33;
    }

    void draw() {
        if(active){
            gotoxy(x,y);     cout<<"****";
            gotoxy(x,y+1);   cout<<" ** ";
            gotoxy(x,y+2);   cout<<"****";
            gotoxy(x,y+3);   cout<<" ** ";
        }
    }

    void erase() {
        if(active){
            for(int i=0;i<4;i++){
                gotoxy(x,y+i);
                cout<<"    ";
            }
        }
    }

    void move() {
        if(active) y++;
    }

    void reset() {
        erase();
        y = 1;
        generate();
    }
};

//----------------------------------
// Game Class
class Game {
private:
    Car car;
    Enemy enemies[2];
    int score;

public:
    Game() {
        score = 0;
    }

    void drawBorder(){  
        for(int i=0; i<SCREEN_HEIGHT; i++){
            for(int j=0; j<17; j++){
                gotoxy(j,i); cout<<"#";
                gotoxy(WIN_WIDTH-j,i); cout<<"#";
            }
        } 
        for(int i=0; i<SCREEN_HEIGHT; i++){
            gotoxy(SCREEN_WIDTH,i); cout<<"#";
        } 
    }

    void updateScore(){
        gotoxy(WIN_WIDTH + 5, 5);
        cout<<"Score: "<<score;
    }


    bool collision(){
        for(int i=0;i<2;i++){
            if(enemies[i].y + 4 >= 22){
                if(abs(enemies[i].x - car.pos) < 5){
                    return true;
                }
            }
        }
        return false;
    }

    void gameOver(){
        system("cls");
        cout<<"\n\n\t----- GAME OVER -----\n";
        cout<<"\tScore: "<<score;
        cout<<"\n\nPress any key to return...";
        _getch();
    }

    void instructions(){
        system("cls");
        cout<<"Instructions";
        cout<<"\n----------------";
        cout<<"\nAvoid enemy cars!";
        cout<<"\nA -> Move Left";
        cout<<"\nD -> Move Right";
        cout<<"\nESC -> Exit Game";
        cout<<"\n\nPress any key to go back...";
        _getch();
    }

    void start(){
        car.pos = WIN_WIDTH/2;
        score = 0;

        enemies[0].active = true;
        enemies[1].active = false;

        enemies[0].y = enemies[1].y = 1;

        enemies[0].generate();
        enemies[1].generate();

        system("cls");
        drawBorder();
        updateScore();

        

        while(true){
            if(_kbhit()){
                char ch = _getch();

                if(ch=='a' || ch=='A') car.moveLeft();
                else if(ch=='d' || ch=='D') car.moveRight();
                else if(ch==27) return;
            }

            car.draw();
            enemies[0].draw();
            enemies[1].draw();

            if(collision()){
                gameOver();
                return;
            }

            Sleep(80);

            car.erase();
            enemies[0].erase();
            enemies[1].erase();

            if(enemies[0].y == 10 && !enemies[1].active)
                enemies[1].active = true;

            enemies[0].move();
            enemies[1].move();

            if(enemies[0].y > SCREEN_HEIGHT-4){
                enemies[0].reset();
                score++;
                updateScore();
            }

            if(enemies[1].y > SCREEN_HEIGHT-4){
                enemies[1].reset();
                score++;
                updateScore();
            }
        }
    }

    void menu(){
        while(true){
            system("cls");

            gotoxy(10,5); cout<<"----- CAR GAME -----"; 
            gotoxy(10,7); cout<<"1. Start Game";
            gotoxy(10,8); cout<<"2. Instructions";
            gotoxy(10,9); cout<<"3. Quit";
            gotoxy(10,11); cout<<"Select option: ";

            char op = _getch();

            if(op=='1') start();
            else if(op=='2') instructions();
            else if(op=='3') exit(0);
        }
    }
};

//----------------------------------
int main(){
    setcursor(0,0);
    srand(time(0));

    Game game;
    game.menu();

    return 0;
}