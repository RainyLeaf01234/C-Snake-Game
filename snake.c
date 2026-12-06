#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<windows.h>
#include<conio.h>
#include<stdbool.h>

#define MAX 50

typedef struct node{
    int row;
    int col;
    struct node *next;
    struct node *prev;
}node;

char map[MAX][MAX];
int edge;
int amount;
int head_row;
int head_col;
int tail_row;
int tail_col;
int length;
node *head;
node *tail;

void hide_cursor(){
    CONSOLE_CURSOR_INFO cursor_info;
    cursor_info.dwSize=1;
    cursor_info.bVisible=FALSE;

    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE),&cursor_info);
}

void gotoxy(int x, int y) {
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void set_color(int color){
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),color);
}

void init_map(){
    for(int i=0;i<=edge+1;i++){
        for(int j=0;j<=edge+1;j++){
            if((i==0||i==edge+1)&&(j==0||j==edge+1)){
                map[i][j]='+';
            }else if(i==0||i==edge+1){
                map[i][j]='-';
            }else if(j==0||j==edge+1){
                map[i][j]='|';
            }else{
                map[i][j]=' ';
            }
        }
    }
}

void print_map(){
    for(int i=0;i<=edge+1;i++){
        for(int j=0;j<=edge+1;j++){
            if(map[i][j]=='*'||map[i][j]=='@'){
                set_color(10);
                printf("%c",map[i][j]);
                set_color(7);
            }else{
                printf("%c",map[i][j]);
            }
        }
        putchar('\n');
    }
}

void food_produce(){
    int radom=rand()%(edge*edge-1);
    amount=(radom==0?(edge*edge-1):radom);
    for(int i=0;i<amount;i++){
        int row,col;
        do{
            int radom_1=rand()%edge;
            int radom_2=rand()%edge;
            row=radom_1==0?edge:radom_1;
            col=radom_2==0?edge:radom_2;
        }while(map[row][col]=='o');
        
        map[row][col]='o';
    }
}

void head_produce(){
    int row,col;
    do{
        int radom_1=rand()%edge;
        int radom_2=rand()%edge;
        row=radom_1==0?edge:radom_1;
        col=radom_2==0?edge:radom_2;
    }while(map[row][col]=='o');

    tail_row=head_row=row;
    tail_col=head_col=col;
    map[head_row][head_col]='*';
}

bool isAlive(){
    if(map[head_row][head_col]=='|'||map[head_row][head_col]=='-'||(map[head_row][head_col]=='@'&&(head_row!=tail_row||head_col!=tail_col))) return false;
    return true;
}

void node_generate(){
    node *new_head=malloc(sizeof(node));
    new_head->row=head_row;
    new_head->col=head_col;
    new_head->next=head;
    head->prev=new_head;
    new_head->prev=NULL;
    head=new_head;
}

void node_delete(){
    map[tail_row][tail_col]=' ';
    tail=tail->prev;
    tail_row=tail->row;
    tail_col=tail->col;
    free(tail->next);
    tail->next=NULL;
}

int main(){
    srand((unsigned)time(NULL));

    printf("GAME SNAKE: controlled by inputting wsad!!!\n");

    start:
    printf("map size(2~48):\n");
    scanf("%d",&edge);
    if(edge<2 || edge>48){
        puts("Invalid map size!");
        goto start;
    }   

    hide_cursor();
    system("cls");
    
    gotoxy(0,0);
    init_map();
    food_produce();
    head_produce();

    print_map();
    printf("YOUR SCORE: 0  ");
    
    head=malloc(sizeof(node));
    head->row=head_row;
    head->col=head_col;
    head->next=NULL;
    head->prev=NULL;
    tail=head;

    while(1){
        int op=_getch();
        op=tolower(op);
        bool moved=false;

        int dx=0,dy=0;
        if(op=='w') dx=-1;
        else if(op=='s') dx=1;
        else if(op=='a') dy=-1;
        else if(op=='d') dy=1;

        if(dx==0&&dy==0) continue;

        head_row+=dx;
        head_col+=dy;
        if(isAlive()){
            moved=true;
            if(map[head_row][head_col]!='o'){
                node_generate();
                map[head_row][head_col]='*';
                if(length==0) map[head_row-dx][head_col-dy]=' ';
                else if(length>0) map[head_row-dx][head_col-dy]='@';

                bool circle=(head_row==tail_row&&head_col==tail_col);
                node_delete();
                if(circle) map[head_row][head_col]='*';
            }else{
                node_generate();
                map[head_row][head_col]='*';
                map[head_row-dx][head_col-dy]='@';

                length++;
            }
        }else break;

        if(moved){
            gotoxy(0,0);
            print_map();
            gotoxy(12,edge+2);
            printf("%d  ",length);
        }
    }

    putchar('\n');
    puts("END!!!");

    node *p=head;
    while(p!=NULL){
        node *q=p->next;
        free(p);
        p=q;
    }

    return 0;
}