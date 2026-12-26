
#include <iostream>
#include <vector>

#include <ctime>
#include <algorithm>
#include <cstdlib>

int main(){

    std::cout<<"strat AI test is \n\n\n";


    std::vector<std::string> map={
        "#0##0##0###",
        "#######0###",
        "00000##0###",
        "#0#00#0##0#",
        "00#########",
        "#0#0###0###",
        "#0#0#######",
        "##0#E#0####"
    };
    const int H = 8;
    const int W=11;
    double Q[H][W][4]={};

    int rand_procend= 30; //рандом шанс пойти на рандом
    int dy[4] = {-1, 1, 0, 0};
    int dx[4] = {0, 0, -1, 1};


    for(int i=0;i<10000;i++){

        int y=0;
        int x=0;

        while(true){
            int actrin;

            if(rand() % 100 < rand_procend){ // получение рандом хода
                actrin=rand() % 4;
            }
            else{
                actrin=0;
                for(int a = 1;a<4;a++){
                    if(Q[y][x][a]>Q[y][x][actrin]) actrin=a;
                }
            }
            int nx=x+dx[actrin];
            int ny=y+dy[actrin];

            double reward=0;
            bool done = false;


            if(nx<0||ny<0||nx>=W|| ny>=H || map[ny][nx] == '0'){
                reward=-100;
                done = true;
            }
            else if(map[ny][nx]=='E'){
                reward=100;
                done = true;
            }
            else{
                reward=-1;
            }



            double max_next_map_Q= 0;
            if(!done){
                max_next_map_Q=Q[ny][nx][0];
                for (int a=1;a<4;a++){
                    max_next_map_Q= std::max(max_next_map_Q, Q[ny][nx][a]);

                }

            }
            Q[y][x][actrin]+= 0.3*(reward+0.5*max_next_map_Q-Q[y][x][actrin]);

            if(done){
                break;
            }
            y= ny;
            x= nx;
        }
    }

    std::cout<<"AI finished works\n\n";
    std::vector<std::string> finsh_map=map;
    int x=0;
    int y=0;
    for(int g =0;g<40;g++){
        finsh_map[y][x]= '+';
        if(map[y][x]=='E'){break;}

        int best_action=0;
        for(int f=1;f<4;f++){
            if(Q[y][x][f] >Q[y][x][best_action])best_action=f;
        }
        y+= dy[best_action];
        x+= dx[best_action];
    }
    for(const std::string& g: finsh_map){
        std::cout<<g<<'\n';
    }
}
