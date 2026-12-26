#include <iostream>
#include <bitset>
#include <string.h>
#include <windows.h>


int main(){
    std::string fff;
    std::getline(std::cin, fff);

    char data[fff.size()];
    int HEX[fff.size()];

    int i=0;
    for (const auto a: data){
        if(std::isspace(fff[i])){
            std::cout<<" spase ";
            continue;

        }
        data[i]= fff[i];
        std::cout<<(int)data[i]<<' ';
        i++;
    }
    std::cout<<'\n';
    for(int i=0;i<fff.size();i++){
        if(std::isspace(fff[i])){
            std::cout<<" spase ";
            continue;

        }
        std::cout<<fff[i]<<'('<<data[i]<<") ";
        HEX[i]=(int)data[i];
    }
    std::cout<<"\n2 coder\n";
    for(const auto a: HEX){

        std::cout<<std::bitset<8>(a)<<' ';
    }




}
