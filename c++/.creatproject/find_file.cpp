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
    std::string pathFile=argv[2];

    json_s ALLFILEPATH(".filesTXT/allfilepath.json");
    int i=0;
    struct pathFILESI{
    std::string name;
    std::string path;
    std::string type="none";
    };
    std::vector<pathFILESI> masiv;
    if(!std::filesystem::exists(pathFile))return -1;
    for(const auto g: fs::directory_iterator(pathFile)){
        std::string name = g.path().stem().string();
        std::string type;
        std::string paths=g.path().string();
        for(const auto c: fs::directory_iterator(g.path().string())){
            if(c.path().stem().string()=="main"){
                type= c.path().extension().string();
                break;
            }
            
        }
        masiv.push_back({name,paths,type});
    }
    for(const auto g: fs::directory_iterator(pathFile)){
        std::string path = g.path().string();
        
        
        ALLFILEPATH.data[i][1] = masiv[i].name;
        ALLFILEPATH.data[i][0] = masiv[i].type;
        ALLFILEPATH.data[i][2] = masiv[i].path;

        i++;

    }



    return 0;
}