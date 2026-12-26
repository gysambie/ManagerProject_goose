#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>
#include <windows.h>
#include "json.hpp"
#include <iterator>


bool CreateProcess(std::string path_args){
    STARTUPINFOA si = {sizeof(si)}; //делаем переменную для настроек создания процесса при отсудствии файла настроек
    PROCESS_INFORMATION pi; // переменная иформацыя процесса
    std::cout<<path_args<<'\n';
    
    
     //проверка на существование файла settings-настроек
        if(CreateProcessA(NULL, path_args.data(),NULL,NULL, FALSE, CREATE_NO_WINDOW,NULL,NULL,&si,&pi)){// это команда сделана для запуска любой exe программы и не только в неё входят не мало пораметров я к сожедению не все помню так что врать не буду

            CloseHandle(pi.hProcess); //это чтобы не было утечки
            CloseHandle(pi.hThread); //это чтобы не было утечки
            WaitForSingleObject(pi.hThread, INFINITE);// это чтобы программа дождолась выполнения и не шла дальше
        }
        else{
            std::cerr<<"error no createProces - start ide";
            return -1;
        }
    return true;

}


int main(int args,char *argv[]){
    // Проверка на то что есть ли у человека код он обычно 2 
    if(!args==2){
        std::cerr<<"1Eerror no argument";
        return -1;
    }
    std::string pathProject = (std::filesystem::exists(argv[2])) ? argv[2] : "null";//создание и проверка существует ли файл ести да то переменная pathProject будет ровняться пути который передали а иначе null - пустота
    std::string path; //делаем переменную path
   
    // делаем json масив
    nlohmann::json setting;
    
    std::string cmd = "modules/creat_saves_FILE.exe 2 .filesTXT settings.json";//сделал путь к файлу и аргументы к нему - 2 это код, путь куда и как его будут звать
    if(!std::filesystem::exists(".filesTXT/settings.json")){
        CreateProcess(cmd);
    }


    
    std::ifstream file(".filesTXT/settings.json");//создание файла точнее отрытие
    std::string textSetingss((std::istreambuf_iterator<char>(file)),std::istreambuf_iterator<char>());//автоматический цыкл вщятие всего текста из файла
    setting= nlohmann::json::parse(textSetingss);// parse позволяет текс перенести в json главое чтобы всё подхаодило

    path=setting["path_IDE"]; // записываем путь в переменную пачь из переменной path_ide которая находится в json фале


    if( !std::filesystem::exists(pathProject)){std::cerr<<"error pathProject==NULL"; return -1;}
    std::cout<<path+" "+pathProject<<'\n';
    if(!std::filesystem::exists(pathProject)){// проверка существуетли файл filesystem библеотека для роботы с файлами exits это проверка существуетли этот файла и в ( пишем путь я прередал переменную path) в начале стоит ! это значит что если файл будет то это true и то что в {вополнится} а нам не надо такова по этому есть оператор ! он делает этот true в false
        std::cerr<<"2Error no file";
        return -1;
    } 
    CreateProcess(path +" "+ pathProject);



    


    


}