#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include "json.hpp"
#include <windows.h>
#include <iterator>
namespace fs=std::filesystem;
int main(int argc, char *argv[]){
    STARTUPINFOA si={sizeof(si)};
    PROCESS_INFORMATION pi;
    if(!argc == 2){std::cerr<<"no argument"; exit(-1);}
    
    std::ifstream fileSettings(".filesTXT/settings.json");
    if(!fileSettings.is_open()){
        std::string data="modules/createfilesave.exe 2 .filesTXT";
        if(CreateProcessA(NULL,data.data(),NULL,NULL,FALSE,CREATE_NO_WINDOW,NULL,NULL, &si, &pi)){
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
            WaitForSingleObject(pi.hProcess, INFINITE);
        }
    }
    if(!fileSettings.is_open()){
        std::cerr<<"ERROR no open file";
        exit(-1);
    }
    nlohmann::json filesettingl = nlohmann::json::parse(fileSettings);
    std::string nameProject=argv[2];
    std::string path=argv[2];
    std::cout<<path<<'\n';
    if(fs::exists(path)!=true){
        std::cerr<<"dont normal file\n";
        exit(-1);
    }
    fs::remove_all(path);
    std::cout<<path<<"           "<<filesettingl["path_project"]<<'/'+nameProject;
    return 0;
}