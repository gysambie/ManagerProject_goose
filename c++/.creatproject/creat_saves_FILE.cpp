#include "json.hpp"
#include <iostream>
#include <fstream>
#include <filesystem>



class CreateJsonSetting{
    public:
        nlohmann::json data;
        std::string path;
        std::ofstream file;
        CreateJsonSetting(std::string p):path(p),file(p){
            
            if(!file.is_open()){
                std::cerr<<"ERROR NO FILE";
                exit(-1);
            }
            std::cout<<"Create File Saving";
            file << data.dump(4);
        }
        ~CreateJsonSetting(){
            if(!file.is_open()){
                std::cerr<<"ERROR NO FILE";
                
                exit(-1);
            }
            file<<"";
            file << data.dump(4);
        }


};
int main(int argc,char *argv[]){
    
   
    if(!argc==2){
        std::cerr<<"ERROR NO MODUL PARAMETRS";
        return -1;
    }
    
    nlohmann::json defald;
    defald["path_project"] = "projects";
    CreateJsonSetting test(argv[2]);
    test.data=defald;


}