#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>
#include <map>
#include "json.hpp"
#include <vector>
namespace fs = std::filesystem;
using json = nlohmann::json;

class json_s{
    public:
        std::string path;
        std::ofstream file;
        std::string nameFile;
        json data;
        
        
        json_s(std::string paths):path(paths) ,file(paths){
            
            if(!file.is_open()){
                std::cerr<<"ERROR NO FILE";
            }
            std::cout<<"creat json themes"<<paths<<'\n';
            
        }
        ~json_s(){
            if(!file.is_open()){
                std::cerr<<"ERROR NO FILE";
            }
            file << data.dump(4);
        }
        bool openfile(std::string path){
            if(!fs::exists(path)){
                std::cerr<<"no file open\n";
                return false;
            }
            std::ifstream file(path);
            if(file.peek()==std::fstream::traits_type::eof()){
                data=json::object();
                 return true;
            }
            try{
                file>>data;
            }
            catch(const json::parse_error& e){
                std::cerr << "Ошибка разбора JSON: " << e.what() << '\n';
                return false;
            }
            
        }

};




int main(int argc, char *argv[]){
    
    if(!argc==2)return -1;
    

    json_s ALLFILEPATH(".filesTXT/allthemepath.json");
    
    struct pathFILESI{
        std::string name;
        std::string path;
    
    };
    std::vector<pathFILESI> masiv;
    for(const auto g: fs::directory_iterator("themes")){
        std::string name = g.path().stem().string();
        std::string paths=g.path().string();
       
        masiv.push_back({name,paths});
    }
    if(!fs::exists("projects")){return -1;}
    int i=0;
    for(const auto g: fs::directory_iterator("themes")){
        std::string path = g.path().string();
        ALLFILEPATH.data[i]["name"] = masiv[i].name;
        ALLFILEPATH.data[i]["path"] = masiv[i].path;
        i++;
    }



    return 0;
}