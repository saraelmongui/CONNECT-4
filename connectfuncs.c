#include "connectfuncs.h"
void initializeboard(game*g){
    for(int i=0;i<6;i++){
        for(int j=0;j<7;j++){
            g->board[i][j]=' ';
        }
    }
}
game creategame(int id,int mode){
    game g={id,0,0,mode,1};
    sprintf(g.fn,"game_%d.txt",id);
    initializeboard(&g);
    printf("\nEnter player #1 full name (first, middle, last name): ");
    gets(g.p1.name);
    printf("Enter player #1 age: ");
    scanf("%d",&g.p1.age);
    g.p1.totalmatches=g.p1.win=g.p1.loss=g.p1.draw=g.p1.bestscore=0;
    g.lastmove=g.redolast=NULL;
    if(mode==1){
        printf("\nEnter player #2 full name (first, middle, last name): ");
        getchar();
        gets(g.p2.name);
        printf("Enter player #2 age: ");
        scanf("%d",&g.p2.age);
        g.p2.totalmatches=g.p2.win=g.p2.loss=g.p2.draw=g.p2.bestscore=0;
    }else {
        strcpy(g.p2.name,"Computer");
        g.complastmove=g.redocomplast=NULL;
    }
    time_t current;
    time(&current);
    struct tm* local=localtime(&current);
    strftime(g.time,sizeof(g.time),"%Y-%m-%d %H:%M:%S",local);
    return g;
}
void printgame(game*g){
    if(g->mode==1)printf("\n\nCONNECT 4  |  Game ID: #%d  |  Mode: PvP\n\n",g->id);
    else printf("\nCONNECT 4  |  Game ID: #%d  |  Mode: PvC\n\n",g->id);
    printf("\033[1;34mPlayer 1 (X): %-30s (Age: %d)\t\tScore: %d\n",g->p1.name,g->p1.age,g->score1);
    if(g->mode==1)printf("Player 2 (O): %-30s (Age: %d)\t\tScore: %d\033[0m\n\n",g->p2.name,g->p2.age,g->score2);
    else printf("Player 2 (O): %-40s\t\tScore: %d\033[0m\n\n",g->p2.name,g->score2);
    if(g->turn==1)printf("\033[1;33mCurrent turn: %s [X]\033[0m\n\n",g->p1.name);
    else printf("\033[1;33mCurrent turn: %s [O]\033[0m\n\n",g->p2.name);
    printf("\t\t  1   2   3   4   5   6   7\n");
    printf("\t\t\033[1;31m+---+---+---+---+---+---+---+\033[0m\n");
    for(int i=0;i<6;i++){
        printf("\t\t");
        for(int j=0;j<7;j++){
         printf("\033[1;31m|\033[0m %c ",g->board[i][j]);
        }
        printf("\033[1;31m|\033[0m\n");
        printf("\t\t\033[1;31m+---+---+---+---+---+---+---+\033[0m\n");
    }
    printf("\n\033[1;32m[1-7] Drop | [U] Undo | [R] Redo | [N] Restart | [S] Save | [Q] Quit\033[0m\n");
}
int isfull(game*g){
    for(int j=0;j<7;j++){
        if(g->board[0][j]==' ')return 0;
    }
    return 1;
}
int isvalidmove(game*g,int jindex){
    if(g->board[0][jindex]==' ')return 1;
    return 0;
}
void makemove(game*g,int jindex){
    int i;
    for(i=5;i>=0;i--){
        if(g->board[i][jindex]==' '){
            if(g->turn==1)g->board[i][jindex]='X';
            else g->board[i][jindex]='O';
            break;
        }
    }
    if(g->mode==2&&g->turn==2)g->complastmove=&(g->board[i][jindex]);
    else g->lastmove=&(g->board[i][jindex]);
    if(g->mode==2)g->redocomplast=NULL;
    g->redolast=NULL;
}
void changeturn(game*g){
    if(g->turn==1)g->turn=2;
    else g->turn=1;
}
void updatescore(game*g){
    int c,sum=0,chain;
    if(g->turn==1)c='X';
    else c='O';
    //calculating vertical chains
    for(int j=0;j<7;j++){
        chain=0;
        for(int i=5;i>=0;i--){
            if(g->board[i][j]==' ')break;
            if(g->board[i][j]==c)chain++;
            else if(chain>=4)break;
            else chain=0;
        }
        addscore(chain,&sum);
    }
    //calculating horizontal chains
    for(int i=0;i<6;i++){
        chain=0;
        for(int j=0;j<7;j++){
            if(g->board[i][j]==c)chain++;
            else if(chain>=4)break;
            else chain=0;
        }
        addscore(chain,&sum);
    }
    //calculating \ diagonal chains
    //upper tri (\ chains)
    for(int col=0;col<4;col++){
        int i=0;
        chain=0;
        for(int j=col;j<7&&i<6;j++){
            if(g->board[i][j]==c)chain++;
            else if(chain>=4)break;
            else chain=0;
            i++;
        }
       addscore(chain,&sum);
    }
    //lower tri (\ chains)
    for(int row=1;row<3;row++){
        int j=0;
        chain=0;
        for(int i=row;i<6&&j<7;i++){
            if(g->board[i][j]==c)chain++;
            else if(chain>=4)break;
            else chain=0;
            j++;
        }
        addscore(chain,&sum);
    }
    //calculating / diagonal chains
    //upper tri
    for(int col=6;col>2;col--){
        int i=0;
        chain=0;
        for(int j=col;j>=0&&i<6;j--){
            if(g->board[i][j]==c)chain++;
            else if(chain>=4)break;
            else chain=0;
            i++;
        }
        addscore(chain,&sum);
    }
    //lower tri
    for(int row=1;row<3;row++){
        int j=6;
        chain=0;
        for(int i=row;i<6&&j>=0;i++){
            if(g->board[i][j]==c)chain++;
            else if(chain>=4)break;
            else chain=0;
            j--;
        }
        addscore(chain,&sum);
    }
    //updating score
    if(g->turn==1)g->score1=sum;
    else g->score2=sum;
}
void addscore(int chain,int*sum){
    switch(chain){
        case 4:
            (*sum)+=100;
           break;
        case 5:
            (*sum)+=150;
            break;
        case 6:
        case 7:
            (*sum)+=200;
            break;
        default:break;
    }
}
void announceres(game*g){
    if(g->score1==g->score2)printf("\n\033[1;35mDraw!\033[0m\n");
    else if((g->score1)>(g->score2))printf("\n\033[1;35m%s wins!\033[0m\n",g->p1.name);
    else printf("\n\033[1;35m%s wins!\033[0m\n",g->p2.name);
}
void undolast(game*g){
    if(g->mode==2){
       g->redocomplast=g->complastmove;
       *(g->complastmove)=' ';
       g->complastmove=NULL;
    }
    g->redolast=g->lastmove;
    *(g->lastmove)=' ';
    g->lastmove=NULL;
}
void redomove(game*g){
    if(g->turn==1){
        *(g->redolast)='X';
    }
    else *(g->redolast)='O';
    g->lastmove=g->redolast;
    g->redolast=NULL;
    if(g->mode==2){
        *(g->redocomplast)='O';
        g->complastmove=g->redocomplast;
        g->redocomplast=NULL;
    }
}
void restart(game*g){
    for(int i=0;i<6;i++){
        for(int j=0;j<7;j++){
            g->board[i][j]=' ';
        }
    }
    g->score1=0;
    g->score2=0;
    g->turn=1;
}
void changemode(game*g){
    if(g->mode==1){
        strcpy(g->p2.name,"Computer");
        g->mode=2;
    }
    else{
        printf("\nEnter player #2 full name (first, middle, last name): ");
        getchar();
        gets(g->p2.name);
        printf("Enter player #2 age: ");
        scanf("%d",&(g->p2.age));
        g->mode=1;
    }
}
void savegame(game*g){
    FILE*f=fopen(g->fn,"w");
    if(!f){printf("\033[1;31mERROR: FAILED TO SAVE FILE.\033[0m");exit(1);}
    fprintf(f,"GAME_ID: %-4d\n",g->id);
    fprintf(f,"TIMESTAMP: %-30s\n",g->time);
    if(g->mode==1)fprintf(f,"MODE: PvP\n");
    else fprintf(f,"MODE: PvC\n");
    fprintf(f,"TURN: %d\n",g->turn);
    fprintf(f,"PLAYER1_NAME: %-30s\n",g->p1.name);
    fprintf(f,"PLAYER1_SCORE: %-5d\n",g->score1);
    fprintf(f,"PLAYER2_NAME: %-30s\n",g->p2.name);
    fprintf(f,"PLAYER2_SCORE: %-5d\n",g->score2);
    fprintf(f,"BOARD:");
    for(int i=0;i<6;i++){
        fprintf(f,"\n");
        for(int j=0;j<7;j++){
           if(g->board[i][j]==' ')fprintf(f,". ");
           else fprintf(f,"%c ",g->board[i][j]);
        }
    }
    fclose(f);
}
int lookforplayer(char*pname){
    //return position -1 if not found, else return line position (cursor at start)
    FILE*f=fopen("player_name.txt","r");
    if(!f){printf("\033[1;31mERROR: player_name.txt FILE NOT FOUND.\033[0m");exit(1);}
    int pos=-1;
    char line[60];
    fgets(line,60,f);
    while(!feof(f)){
        if(strstr(line,pname)!=NULL){
            fseek(f,-58,SEEK_CUR);
            pos=ftell(f);
            break;
        }
        fgets(line,60,f);
    }
    fclose(f);
    return pos;
}
int getplayerage(int pos){
    int age;
    FILE*f=fopen("player_name.txt","r");
    if(!f){printf("\033[1;31mERROR: player_name.txt FILE NOT FOUND.\033[0m");exit(1);}
    fseek(f,pos+31,SEEK_SET);
    fscanf(f,"%d",&age);
    fclose(f);
    return age;
}
game loadgame(int loadid){
    game g;
    char modestr[4];
    g.id=loadid;
    sprintf(g.fn,"game_%d.txt",loadid);
    FILE*f=fopen(g.fn,"r");
    if(!f){printf("\033[1;31mERROR: Game not found.\033[0m\n\n");g.mode=-1;return g;}
    time_t current;
    time(&current);
    struct tm* local=localtime(&current);
    strftime(g.time,sizeof(g.time),"%Y-%m-%d %H:%M:%S",local);
    fseek(f,64,SEEK_SET);
    fscanf(f,"%s\n",modestr);
    if(!strcmp(modestr,"PvP"))g.mode=1;
    else g.mode=2;
    fscanf(f,"TURN: %d\n",&g.turn);
    fseek(f,14,SEEK_CUR);
    fscanf(f,"%s\n",g.p1.name);
    fseek(f,15,SEEK_CUR);
    fscanf(f,"%d\n",&g.score1);
    fseek(f,14,SEEK_CUR);
    fscanf(f,"%s\n",g.p2.name);
    fseek(f,15,SEEK_CUR);
    fscanf(f,"%d\n",&g.score2);
    fseek(f,6,SEEK_CUR);
    for(int i=0;i<6;i++){
        for(int j=0;j<7;j++){
            fscanf(f,"\n");
            char c;
            fscanf(f,"%c ",&c);
            if(c=='.'){
                g.board[i][j]=' ';
            }
            else g.board[i][j]=c;
        }
    }
    g.p1.totalmatches=g.p1.win=g.p1.loss=g.p1.draw=g.p1.bestscore=0;
    g.lastmove=g.redolast=NULL;
    g.p1.age=getplayerage(lookforplayer(g.p1.name));
    if(g.mode==1){
       g.p2.totalmatches=g.p2.win=g.p2.loss=g.p2.draw=g.p1.bestscore=0;
       g.p2.age=getplayerage(lookforplayer(g.p2.name));
    }
    else{
       g.complastmove=g.redocomplast=NULL;
    }
    fclose(f);
    return g;
}
void saveplayer(player*p){
    int pos=lookforplayer(p->name);
    FILE*f=fopen("player_name.txt","r+");
    if(pos==-1){
        fseek(f,0,SEEK_END);
        fprintf(f,"%-30s %-3d %-3d %-3d %-3d %-3d %-5d\n",p->name,p->age,p->totalmatches,p->win,p->loss,p->draw,p->bestscore);
    }
    else {
        int best,tmatches,w,l,d;
        fseek(f,pos+35,SEEK_SET);
        fscanf(f,"%d",&tmatches);
        fscanf(f,"%d",&w);
        fscanf(f,"%d",&l);
        fscanf(f,"%d",&d);
        fscanf(f,"%d",&best);
        if((p->bestscore)>best)best=p->bestscore;
        tmatches+=p->totalmatches;
        w+=p->win;
        l+=p->loss;
        d+=p->draw;
        fseek(f,pos,SEEK_SET);
        fprintf(f,"%-30s %-3d %-3d %-3d %-3d %-3d %-5d\n",p->name,p->age,tmatches,w,l,d,best);
    }
    fclose(f);
}
int isempty(game*g){
    for(int i=0;i<6;i++){
        for(int j=0;j<7;j++){
            if(g->board[i][j]!=' ')return 0;
        }
    }
    return 1;
}
int findgames(){
    //returns 0 if no saved games exist
    int found=0;
    char *dir_path=".";
    char *prefix="game_";
    DIR *dir=opendir(dir_path);
    if(dir==NULL){printf("error");exit(1);}
    struct dirent *entry;
    while((entry=readdir(dir))!=NULL){
        if(strncmp(entry->d_name,prefix,5)==0){
            found=1;
            break;
        }
    }
    closedir(dir);
    return found;
}
void savetorecord(game*g){
    FILE*f=fopen("match_history.txt","a");
    if(!f){printf("\033[1;31mERROR: match_history.txt FILE NOT FOUND.\033[0m");exit(1);}
    char outcome[15];
    char modestr[4];
    if(g->mode==1)strcpy(modestr,"PvP");
    else strcpy(modestr,"PvC");
    if(g->score1==g->score2)strcpy(outcome,"Draw");
    else if((g->score1)>(g->score2))strcpy(outcome,"Player 1 Win");
    else strcpy(outcome,"Player 2 Win");
    time_t current;
    time(&current);
    struct tm* local=localtime(&current);
    strftime(g->time,sizeof(g->time),"%Y-%m-%d %H:%M:%S",local);
    fprintf(f,"ID: %d %-30s MODE: %-3s P1: %-30s P2: %-30s S1: %-5d S2: %-5d %-15s\n",g->id,g->time,modestr,g->p1.name,g->p2.name,g->score1,g->score2,outcome);
    fclose(f);
}
void showtop(){
    FILE*f=fopen("player_name.txt","r");
    if(!f){printf("\033[1;31mERROR: player_name.txt FILE NOT FOUND.\033[0m");exit(1);}
    int i=0;
    int end;
    fseek(f,0,SEEK_END);
    end=ftell(f);
    if(end==0){printf("\033[1;31mNo players found.\033[0m\n\n");return;}
    rewind(f);
    player*p=(player*)malloc((end/58)*sizeof(player));
    if(!p){printf("\033[1;31mError: dynamic allocation of players failed.\033[0m");exit(1);}
    while(!feof(f)){
        fscanf(f,"%s",p[i].name);
        fscanf(f,"%d",&p[i].age);
        fscanf(f,"%d",&p[i].totalmatches);
        fscanf(f,"%d",&p[i].win);
        fscanf(f,"%d",&p[i].loss);
        fscanf(f,"%d",&p[i].draw);
        fscanf(f,"%d\n",&p[i].bestscore);
        i++;
    }
    int swapped=1;
    player temp;
    for(int pass=1;pass<i&&swapped;pass++){
        swapped=0;
        for(int j=0;j<i-pass;j++){
            if((p[j].bestscore)<(p[j+1].bestscore)){
                swapped=1;
                temp=p[j];
                p[j]=p[j+1];
                p[j+1]=temp;
            }
            else if(p[j].bestscore==p[j+1].bestscore){
                if((p[j].win)<(p[j+1].win)){
                    swapped=1;
                    temp=p[j];
                    p[j]=p[j+1];
                    p[j+1]=temp;
                }
            }
        }
    }
    printf("\033[1;33m\nTop Players Leaderboard: \033[0m\n");
    for(int j=0;j<i;j++){
        printf("#%d | %s | %d | %d-%d-%d | %d\n",j+1,p[j].name,p[j].bestscore,p[j].win,p[j].loss,p[j].draw,p[j].totalmatches);
    }
    fclose(f);
    free(p);
}
void searchbyname(char*pname){
    int pos=lookforplayer(pname);
    if(pos==-1){printf("\033[1;31mPlayer not found.\033[0m\n");return;}
    FILE*f=fopen("player_name.txt","r");
    if(!f){printf("\033[1;31mERROR: player_name.txt FILE NOT FOUND.\033[0m");return;}
    player p;
    fseek(f,pos,SEEK_SET);
    fscanf(f,"%s",p.name);
    fscanf(f,"%d",&p.age);
    fscanf(f,"%d",&p.totalmatches);
    fscanf(f,"%d",&p.win);
    fscanf(f,"%d",&p.loss);
    fscanf(f,"%d",&p.draw);
    fscanf(f,"%d\n",&p.bestscore);
    printf("Name: %s | Highest score: %d | Total matches played: %d | W-L-D: %d-%d-%d\n\n",pname,p.bestscore,p.totalmatches,p.win,p.loss,p.draw);
    FILE*fp=fopen("match_history.txt","r");
    if(!fp){printf("\033[1;31mERROR: match_history.txt FILE NOT FOUND.\033[0m");fclose(f);return;}
    int end;
    char line[170];
    fseek(fp,0,SEEK_END);
    end=ftell(fp);
    if(end==0){printf("\033[1;31mNo games completed.\033[0m\n\n");return;}
    rewind(fp);
    while(!feof(fp)){
        fgets(line,170,fp);
        if(strstr(line,pname)!=NULL){
            printf("%s\n\n",line);
        }
    }
    printf("\033[1;33mEnd of games played by %s.\033[0m\n",pname);
    fclose(fp);
    fclose(f);
}
void lookuphighest(){
    FILE*f=fopen("player_name.txt","r");
    if(!f){printf("\033[1;31mERROR: player_name.txt FILE NOT FOUND.\033[0m");return;}
    int highscore=0;
    char top[10][30];
    int i=0,linepos=0;
    player p;
    while(!feof(f)){
        linepos=ftell(f);
        fscanf(f,"%s",p.name);
        fseek(f,linepos+51,SEEK_SET);
        fscanf(f,"%d\n",&p.bestscore);
        if(p.bestscore>highscore){
            highscore=p.bestscore;
            memset(top,0,sizeof(top));
            i=1;
            strcpy(top[i-1],p.name);
        }
        else if(p.bestscore==highscore){
            strcpy(top[i],p.name);
            i++;
        }
    }
    printf("\033[1;33mPlayer(s) with highest score %d:\033[0m\n",highscore);
    for(int j=0;j<i;j++){
        printf("%s\n",top[j]);
    }
    printf("\n");
    FILE*fp=fopen("match_history.txt","r");
    if(!fp){printf("\033[1;31mERROR: match_history.txt FILE NOT FOUND.\033[0m");fclose(f);return;}
    int end;
    char line[170];
    char highstr[6];
    sprintf(highstr,"%d",highscore);
    fseek(fp,0,SEEK_END);
    end=ftell(fp);
    if(end==0){printf("\033[1;31mNo games completed.\033[0m\n\n");return;}
    rewind(fp);
    while(!feof(fp)){
        fgets(line,170,fp);
        if(strstr(line,highstr)!=NULL){
            printf("%s\n\n",line);
        }
    }
    printf("\033[1;33mEnd of highscore games.\033[0m\n");
    fclose(fp);
    fclose(f);
}
void printrecent(){
    FILE*f=fopen("match_history.txt","r");
    if(!f){printf("\033[1;31mERROR: match_history.txt FILE NOT FOUND.\033[0m");return;}
    int n;
    int end;
    char line[170];
    fseek(f,0,SEEK_END);
    end=ftell(f);
    rewind(f);
    if(end/157<5)n=end/157;
    else n=5;
    for(int i=0;i<n;i++){
        fseek(f,-(i+1)*157,SEEK_END);
        fgets(line,170,f);
        printf("%s\n\n",line);
    }
    printf("\033[1;33mEnd of recent games.\033[0m\n");
    fclose(f);
}
void filterbydate(int day,int month,int year){
    char date[11];
    char daystr[3],monthstr[3];
    if(day<10)sprintf(daystr,"0%d",day);
    else sprintf(daystr,"%d",day);
    if(month<10)sprintf(monthstr,"0%d",month);
    else sprintf(monthstr,"%d",month);
    sprintf(date,"%d-%s-%s",year,monthstr,daystr);
    FILE*f=fopen("match_history.txt","r");
    if(!f){printf("\033[1;31mERROR: match_history.txt FILE NOT FOUND.\033[0m");return;}
    int end;
    char line[170];
    fseek(f,0,SEEK_END);
    end=ftell(f);
    if(end==0){printf("\033[1;31mNo games completed.\033[0m\n\n");return;}
    rewind(f);
    while(fgets(line,170,f)!=NULL){
        if(strstr(line,date)!=NULL){
            printf("%s\n\n",line);
        }
    }
    printf("\033[1;33mEnd of list of games.\033[0m\n");
    fclose(f);
}
