
#include <iostream>
#include <string>
#include <bitset>
int main(){
   std::string input;
   std::getline(std::cin,input);

   for(const auto a: input){
       if(a==' '){
          continue;
       }
       std::cout<<(int)a<<' ';

   }
   char all[input.size()];

   std::cout<<'\n' <<"size("<< input.size()<<")\n\n";


   for(int i=0;i<input.size();i++){
       if(std::isspace(input[i]) || std::isspace(all[i])){
          std::cout<<input[i]<<' '<<all[i];
       }
       all[i]=input[i];
       std::cout<<all[i]<<'('<<(int)all[i]<<") ";
   }




}
