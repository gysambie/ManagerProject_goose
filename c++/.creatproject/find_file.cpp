#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>
#include <map>
#include "json.hpp"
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
            std::cout<<"creat json"<<paths<<'\n';
            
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
    std::string pathFile=*argv;

    json_s ALLFILEPATH(".filesTXT/allfilepath.json");
    int i=0;
    for(const auto g: fs::directory_iterator("projects")){
        std::string path = g.path().string();
        ALLFILEPATH.data[i] = path;
        i++;

    }



    return 0;
}