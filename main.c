#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <dirent.h>
#include "connectfuncs.h"
void printdash(){
    char*dash="----------------------------------------------";
    printf("%83s\n",dash);
}
void playgame(game*g){
    do{
     char choice,c;
     printgame(g);
     printf("Enter choice then press ENTER: ");
     getchar();
     choice=getchar();
     while(!((choice>='1'&&choice<='7'&&isvalidmove(g,choice-'1'))||
             ((choice=='u'||choice=='U')&&g->lastmove!=NULL)||
             ((choice=='r'||choice=='R')&&g->redolast!=NULL)||choice=='n'||choice=='N'||
             ((choice=='s'||choice=='S')&&!isempty(g))||choice=='q'||choice=='Q')){
        if(choice>='1'&&choice<='7')printf("\033[1;31mINVALID MOVE. Choose again:\033[0m ");
        else if(choice=='u'||choice=='U')printf("\033[1;31mCannot undo move. Choose another option:\033[0m ");
        else if(choice=='r'||choice=='R')printf("\033[1;31mNo move to redo. Choose another option:\033[0m ");
        else if(choice=='s'||choice=='S')printf("\033[1;31mCannot save an empty game. Make at least one move first.\033[0m ");
        else printf("\033[1;31mInvalid, please choose from the choices displayed:\033[0m ");
        if((c=getchar())!='\n'){
            choice=c;
            continue;
        }
        choice=getchar();
     }
     switch(choice){
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
            makemove(g,choice-'1');
            updatescore(g);
            break;
        case 'u':
        case 'U':
            undolast(g);
            if(g->mode==1)changeturn(g);
            continue;
        case 'r':
        case 'R':
            redomove(g);
            if(g->mode==2)continue;
            break;
        case 'n':
        case 'N':
            restart(g);
            char decision;
            printf("Change mode (y/n)? ");
            getchar();
            decision=getchar();
            switch(decision){
             case 'y':
             case 'Y':
              changemode(g);
              break;
             default:break;
            }
            playgame(g);
        case 's':
        case 'S':
            saveplayer(&(g->p1));
            if(g->mode==1)saveplayer(&(g->p2));
            savegame(g);
            printf("\n\033[1;33mGame saved.\033[0m");
            continue;
        case 'q':
        case 'Q':
            saveplayer(&(g->p1));
            if(g->mode==1)saveplayer(&(g->p2));
            exit(0);
        default: break;
     }
     if(g->mode==2&&!isfull(g)){
        changeturn(g);
        int cmove;
        //valid random move between 0-6
        do{
            cmove=rand()%7;
        }while(!isvalidmove(g,cmove));
        makemove(g,cmove);
        updatescore(g);
     }
     changeturn(g);
    }while(!isfull(g));
    printgame(g);
    announceres(g);
    g->p1.bestscore=g->score1;
    g->p2.bestscore=g->score2;
    (g->p1.totalmatches)+=1;
    (g->p2.totalmatches)+=1;
    if(g->score1==g->score2){
        (g->p1.draw)+=1;
        (g->p2.draw)+=1;
    }
    else if((g->score1)>(g->score2)){
        (g->p1.win)+=1;
        (g->p2.loss)+=1;
    }
    else{
        (g->p1.loss)+=1;
        (g->p2.win)+=1;
    }
    saveplayer(&(g->p1));
    if(g->mode==1)saveplayer(&(g->p2));
    remove(g->fn);
    savetorecord(g);
    getchar();
}
int main()
{
    char option,c;
    srand((unsigned int)time(NULL));
    printf("\033[1;33m");
    printdash();
    printf("%45sCONNECT 4 - TOURNAMENT EDITION\n","");
    printdash();
    printf("\033[0m\n");
    printf("\033[1;36m%51s--- MAIN MENU ---\033[0m\n\n","");
    printf("\t\033[1;34m[1]\033[0m New Game: Player 1 vs. Player 2 (PvP)\n");
    printf("\t\033[1;34m[2]\033[0m New Game: Player 1 vs. Computer (PvC)\n");
    printf("\t\033[1;34m[3]\033[0m Load Saved Game (Enter Game ID)\n");
    printf("\t\033[1;34m[4]\033[0m Leaderboard & Match History Queries\n");
    printf("\t\033[1;34m[5]\033[0m How to Play & Scoring Rules\n");
    printf("\t\033[1;34m[6]\033[0m Exit Game\n\n");
    printf("\033[1;33mPlease select an option [1-6]:\033[0m ");
    option=getchar();
    getchar();
    while(option<'1'||option>'6'){
        printf("\033[1;31mInvalid, please choose from [1-6]:\033[0m ");
        option=getchar();
        if((c=getchar())!='\n'){
            option=c;
        }
    }
    switch(option){
     case '1':{
        //random 4 digit id
        int id=rand()%(9000)+1000;
        game g=creategame(id,1);
        playgame(&g);
        break;
     }
     case '2':{
        int id=rand()%(9000)+1000;
        game g=creategame(id,2);
        playgame(&g);
        break;
     }
     case '3':{
        if(!findgames()){
            printf("\033[1;31mNo saved games found!\033[0m\n\n");
            main();
        }
        int id;
        printf("Enter game ID to load saved game: ");
        scanf("%d",&id);
        game g=loadgame(id);
        if(g.mode==-1)main();
        playgame(&g);
        break;
     }
     case '4':{
        char c,choice;
        printf("\n\t\033[1;35m[1]\033[0m Show Top Players Leaderboard\n");
        printf("\t\033[1;35m[2]\033[0m Search by Player Name\n");
        printf("\t\033[1;35m[3]\033[0m Highest Score Record Lookup\n");
        printf("\t\033[1;35m[4]\033[0m Show Recent Matches\n");
        printf("\t\033[1;35m[5]\033[0m Filter Matches by Date\n");
        printf("\n\033[1;33mPlease select an option [1-5]:\033[0m ");
        choice=getchar();
        getchar();
        while(choice<'1'||choice>'5'){
            printf("\033[1;31mInvalid, please choose from [1-5]:\033[0m ");
            choice=getchar();
            if((c=getchar())!='\n'){
                choice=c;
            }
        }
        switch(choice){
        case '1':
            showtop();
            break;
        case '2':
            char pname[30];
            printf("Enter player name to search for: ");
            gets(pname);
            searchbyname(pname);
            break;
        case '3':
            lookuphighest();
            break;
        case '4':
            printrecent();
            break;
        case '5':
            int day,month,year;
            printf("Enter date to filter by (DD/MM/YYYY): ");
            scanf("%d%d%d",&day,&month,&year);
            getchar();
            filterbydate(day,month,year);
            break;
        }
        break;
     }
     case '5':{
        printf("\nConnect 4 is a 2 player board game. Players take turns\n");
        printf("dropping their distinct game pieces ('X' and 'O') from the\n");
        printf("top into \033[1;33mone of seven columns on a 6x7 grid.\033[0m Gravity pulls\n");
        printf("each piece straight down to the lowest unoccupied cell in the\n");
        printf("selected column.\n\nUnlike the classic sudden-death variant where the game\n");
        printf("ends upon the first four-in-a-row, this edition \033[1;33mcontinues until\n");
        printf("all 42 cells on the board are filled\033[0m (or player saves/restarts/quits).\n");
        printf("\nThroughout the match, players earn points by \033[1;32mforming connected chains\n");
        printf("of 4, 5, or 6 identical pieces horizontally, vertically or diagonally.\033[0m\n");
        printf("\n\t4-in-a-row=100 pts\t5-in-a-row=150 pts\t6-in-a-row=200 pts\n\n");
        printf("\033[1;35mPlayer with the highest total score wins!\033[0m\n\n");
        break;
     }
     case '6':{
        exit(0);
     }
     default:break;
    }
    char choice;
    printf("Go back to main menu (y/n)? ");
    choice=getchar();
    switch(choice){
     case 'y':
     case 'Y':
        printf("\n\n");
        getchar();
        main();
        break;
     default:break;
    }
    return 0;
}
