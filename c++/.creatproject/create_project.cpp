#include <vector>
#include <string>
#include "json.hpp"
#include <windows.h>
#include <iterator>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <windows.h>
std::string pathDefault="projects";
bool IsdefaultPath =false;
namespace fs=std::filesystem;
std::string SETTINGS= ".filesTXT/settings.json";



void LOG(std::string words, ...){
    SYSTEMTIME stt;
    GetSystemTime(&stt);
    std::cout<<"TIME: "<<&stt<<"  "<<"LOG: "<<words<<'\n';

}
struct derectoresIF{
    std::string name;
    std::string ALLpath;
    bool is_all_file= false;

};
enum class TypeBuffer{qt,txt};
derectoresIF pathpefub(const std::filesystem::path &path,const std::filesystem::path &pathFinish,const TypeBuffer buferFile){
    std::error_code ec;
    std::filesystem::path pathfilestartbufer;
    if(!std::filesystem::exists(path, ec)){std::cerr<<"ERROR:  "<<ec.message();exit(-1);}

    //QT type
    if(buferFile== TypeBuffer::qt){
        if(!std::filesystem::exists(pathFinish,ec)){
            std::cerr<<ec.message();
            exit(-1);
        }
        for(const auto a:std::filesystem::directory_iterator(path)){
            std::filesystem::copy(
                a, pathFinish,
                std::filesystem::copy_options::recursive |
                std::filesystem::copy_options::overwrite_existing,
                ec
            );
            if(ec){
                std::cerr << "ERROR: " << ec.message() << '\n';
                continue;
            }
        }

    }

    return {};
}
nlohmann::json setSettings(const std::string &pathSettingsJson){
    std::error_code ec;
    if(!std::filesystem::exists(pathSettingsJson,ec)){
        std::cerr<<"ERROR: "<<ec.message();
        return false;
    }
    nlohmann::json jsonInf;
    std::ifstream file(pathSettingsJson);
    if(!file){
        std::cerr<<"ERROR; no loaded file";
        return false;
    }
    jsonInf=nlohmann::json::parse(file);
    return jsonInf;
}
namespace setProject{bool start();}
class Project{
    struct Projects{
        std::string name="none";
        std::string type="none";
        std::string path="none";


    };

    public:
        nlohmann::json gg= setSettings(SETTINGS);
        Projects data;
        bool created=false;
        Project(const std::string &n,std::string t): data{n,t,(std::filesystem::path(gg["path_project"].get<std::string>()) / n).string()} {
        }
        ~Project(){
            if(!created) return;
            std::cout << data.name << '\n';
            std::cout << data.type << '\n';
            std::cout << data.path << '\n';
        }
        void start(){
            if(data.type=="qt"){
                nlohmann::json settingsJSON = setSettings(SETTINGS);
                std::filesystem::path projectPath =
                    std::filesystem::path(settingsJSON["path_project"].get<std::string>()) / data.name;
                std::filesystem::create_directory(projectPath);
                pathpefub("templates/qt_base", projectPath, TypeBuffer::qt);
                created=true;
                return;


            }
            //дописать чтобы роботало с обычными типами
            nlohmann::json settingsjson=setSettings(".filesTXT/settings.json");
            std::string pathFloader=settingsjson["path_project"];

            std::string pathFileMain=settingsjson["path_project"];

            pathFloader+= "/" + data.name;
            pathFileMain+= '/'+data.name+'/'+"main."+data.type;
            std::filesystem::create_directory(pathFloader);
            std::ofstream Main(pathFileMain);

            if(!Main.is_open()){return;}
            if(!std::filesystem::exists("templates")){return;std::cerr<<"no file modules";}
            std::ifstream fileModule("templates/"+data.type+".txt");
            if(!fileModule){return;}
            std::string alltextModule ((std::istreambuf_iterator<char>(fileModule)),std::istreambuf_iterator<char>());
            Main<< alltextModule;
            created=true;
            return;


        }









};
int main(int argc,char *argv[]){
    STARTUPINFOA si = {sizeof(si)};
    PROCESS_INFORMATION pi;
    if(!argc==2){
        std::cerr<<"ERROR NO PARAMETR";
        exit(-1);
    }
    for(const auto g: fs::directory_iterator("templates")){
        //allType.push_back({g.path().filename().string()});
    }
    std::string cmd = "modules/creat_saves_FILE.exe 2 .filesTXT";
    std::ifstream file(".filesTXT/settings.json");
    if(!file.is_open()){
        if(CreateProcessA(NULL,cmd.data(),NULL,NULL,FALSE,CREATE_NO_WINDOW,NULL,NULL,&si,&pi)){
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
        }

    }
    std::string waitst((std::istreambuf_iterator<char>(file)),std::istreambuf_iterator<char>());
    nlohmann::json wait = nlohmann::json::parse(waitst);

    std::string Type=argv[3];

    Project dataTest(argv[2], Type);
    dataTest.start();
    return 0;

}
