#ifndef CONNECTFUNCS_H_INCLUDED
#define CONNECTFUNCS_H_INCLUDED
#include <time.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
typedef struct{
    char name[30];
    int age,bestscore,totalmatches,win,loss,draw;
}player;
typedef struct{
    int id,score1,score2,mode,turn;
    char fn[20];
    char board[6][7];
    char*lastmove;
    char*complastmove;
    char*redolast;
    char*redocomplast;
    player p1,p2;
    char time[30];
}game;
void initializeboard(game*g);
game creategame(int id,int mode);
void printgame(game*g);
int isfull(game*g);
int isvalidmove(game*g,int col);
void makemove(game*g,int col);
void changeturn(game*g);
void updatescore(game*g);
void addscore(int chain,int*sum);
void announceres(game*g);
void undolast(game*g);
void redomove(game*g);
void restart(game*g);
void changemode(game*g);
void savegame(game*g);
int lookforplayer(char*pname);
int getplayerage(int pos);
game loadgame(int loadid);
void saveplayer(player*p);
int isempty(game*g);
int findgames();
void savetorecord(game*g);
void showtop();
void searchbyname(char*pname);
void lookuphighest();
void printrecent();
void filterbydate(int day,int month,int year);

#endif // CONNECTFUNCS_H_INCLUDED
