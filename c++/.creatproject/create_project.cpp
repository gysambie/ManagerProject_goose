#include <fstream>
#include <filesystem>
#include <iostream>
#include <vector>
#include <string>
#include "json.hpp"
#include <windows.h>
#include <iterator>
nlohmann::json set;
std::string pathDefault="projects";
bool IsdefaultPath =false;
namespace fs=std::filesystem;
std::vector<std::string> allType;
std::string create_file(const std::string &filepath,const std::string &nameFile,const std::string &fileType){
    std::string path;
    std::string Filetypes=".";
    if(!fs::exists(filepath)){
        std::cerr<<"ERROR NO PATH FILE";
        exit(-1);
    }
    if(&fileType[0] == "."){
        std::cerr<<"ERROR NO PARAMETR";
        exit(-1);
    }
    Filetypes+=fileType;
    
    
    path=filepath+'/'+nameFile;
    std::cout<<path<<'\n'<<filepath<<'\n'<<fileType<<'\n'<<Filetypes<<'\n'<<path+'/'+"main"+Filetypes;
    fs::create_directory(path);
    std::ofstream filemain(filepath+'/'+nameFile+"/main"+Filetypes);
    std::ifstream fileTalk("templates/"+fileType+".txt");
    if(!fileTalk.is_open()){
        std::cerr<<"ERROR NO template";
        exit(-1);
    }
    std::string time((std::istreambuf_iterator<char>(fileTalk)), std::istreambuf_iterator<char>());
        

    filemain<<time;   
    
    std::cout<<'\n'<<nameFile<<'\n';
    std::cout<<filepath+'/'+nameFile+"/main"+Filetypes<<'\n';
    std::cout<<fileType<<'\n';

    return nameFile,fileType,filepath+'/'+nameFile+"/main"+Filetypes;
}
int main(int argc,char *argv[]){
    STARTUPINFOA si = {sizeof(si)};
    PROCESS_INFORMATION pi;
    if(!argc==2){
        std::cerr<<"ERROR NO PARAMETR";
        exit(-1);
    }
    for(const auto g: fs::directory_iterator("templates")){
        allType.push_back({g.path().filename().string()});
    }
    std::string cmd = "modules/createfilesave.exe 2 .filesTXT\n";
    std::ifstream file(".filesTXT/settings.json\n");
    if(!file.is_open()){
        if(CreateProcessA(NULL,cmd.data(),NULL,NULL,FALSE,CREATE_NO_WINDOW,NULL,NULL,&si,&pi)){
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
        }

    }
    std::string waitst((std::istreambuf_iterator<char>(file)),std::istreambuf_iterator<char>());
    nlohmann::json wait = nlohmann::json::parse(waitst);
    
    std::string Type=argv[3];
    

    create_file(wait["path_project"], argv[2],Type);

}