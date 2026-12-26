#include "json.hpp"
#include <iostream>
#include <fstream>
#include <filesystem>



class CreateJsonSetting{
    public:
        nlohmann::json data;
        std::string path;
        
        CreateJsonSetting(std::string p):path(p){}
        
        bool save(){
            std::ofstream file(path);
            if(!file.is_open()){
                std::cerr<<"ERROR NO FILE";
                
                return false;
            }
            std::cout<<"Create File Saving";
            file << data.dump(4);
            file << "";
            return true;
        }


};
int main(int argc,char *argv[]){
    
   
    if(!argc==2){
        std::cerr<<"ERROR NO MODUL PARAMETRS";
        return -1;
    }
    
    nlohmann::json defald = {
        {"path_project", "projects"}, 
        {"path_themes", "themes"}, 
        {"on_theme", "theme-cyberpunk"},
        {"path_IDE", "none"}

    };
    
    
    

    CreateJsonSetting test(argv[2]);
    
    
    test.data=defald;
    test.save();

}