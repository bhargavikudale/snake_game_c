#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#include <time.h>

#define HEIGHT 20
#define WIDTH 60

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    STOP
};

enum Direction dir;

int score;
int tail_length;
int  fruit_x, fruit_y;
int head_x, head_y;
int tail_x[100];
int tail_y[100];

void setup();
void clear_screen();
void draw();
void input();

int input_available();
void game_play();



int main() {
srand(time(NULL));
HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
DWORD mode;

GetConsoleMode(hOut, &mode);
SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

printf("\x1b[2J\x1b[H");
setup();
system("cls");

while (1) {
draw();
input();
game_play();

int sleep_time = 3000 / (score != 0 ? score : 10);
Sleep(sleep_time);
} 
return 0;
}

void input () {
   if (_kbhit()) {
    char ch = _getch();
    switch (ch)
    {
        case 'a':
        dir = LEFT;
        break;
        case 's':
        dir = DOWN;
        break;
        case 'd':
        dir = RIGHT;
        break;
        case 'w':
        dir = UP;
        break;
        case 'x':
        exit(0);
        break;
        default:
        break;
    }
   }
}

void game_play() {
    
    for (int i = tail_length - 1; i > 0; i--) {
    tail_x[i] = tail_x[i-1];
    tail_y[i] = tail_y[i-1];
    }
    tail_x[0] = head_x;
    tail_y[0] = head_y;

    switch (dir)
    {
        case UP:
        head_y--;
        break;
        case DOWN:
        head_y++;
        break;
        case LEFT:
        head_x--;
        break;
        case RIGHT:
        head_x++;
        break;
        case STOP:
        //do nothing
        break;
    }

    if (head_x < 0) {
    head_x = WIDTH - 1;
    } else if (head_x >= WIDTH) {
    head_x = 0;
    }

    if (head_y < 0) {
    head_y = HEIGHT - 1;
    } else if (head_y >= HEIGHT) {
    head_y = 0;
    }

    for (int i = 0; i < tail_length; i++) {
    if (tail_x[i] == head_x && tail_y[i] == head_y) {
    printf("\n You have hit your tail. GAME OVER !!!");
    exit(0);
    }
    }

if (head_x == fruit_x && head_y == fruit_y) {
score += 10;
tail_length++;
fruit_x = rand() % WIDTH;
fruit_y = rand() % HEIGHT;
}
}

// Is input available from the keyboard
int input_available () {
return _kbhit();
}

void setup () {
head_x = WIDTH / 2;
head_y = HEIGHT / 2;
fruit_x = rand() % WIDTH;
fruit_y = rand() % HEIGHT;
dir = STOP;
score = 0;
tail_length = 0;
}

void draw() {
HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

// Hide cursor
CONSOLE_CURSOR_INFO cursorInfo;
GetConsoleCursorInfo(hConsole, &cursorInfo);
cursorInfo.bVisible = FALSE;
SetConsoleCursorInfo(hConsole, &cursorInfo);

char output[2000];
int pos = 0;

pos += sprintf(output + pos, "\n\nThe Snake Game!!\n");

for (int i = 0; i < HEIGHT + 2; i++) {
for (int j = 0; j < WIDTH + 2; j++) {

if (i == 0 || i == HEIGHT + 1 ||
j == 0 || j == WIDTH + 1) {
output[pos++] = '#';
}
else {
int x = j - 1;
int y = i - 1;
char ch = ' ';

if (x == head_x && y == head_y) {
ch = 'O';
}
else if (x == fruit_x && y == fruit_y) {
ch = 'F';
}
else {
for (int k = 0; k < tail_length; k++) {
if (tail_x[k] == x && tail_y[k] == y) {
ch = 'o';
break;
}
}
}

output[pos++] = ch;
}
}

output[pos++] = '\n';
}

pos += sprintf(output + pos, "Score: %d\n", score);

clear_screen();
fwrite(output, 1, pos, stdout);
fflush(stdout);

}
    



void clear_screen() {
    
HANDLE hConsole = 
GetStdHandle(STD_OUTPUT_HANDLE);
COORD position = {0, 0};
SetConsoleCursorPosition(hConsole, position);
}

