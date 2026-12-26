#include <windows.h>
#include <iostream>
#include <commdlg.h>
#include <string>

std::string recod8utf(const wchar_t* w){
    int n = WideCharToMultiByte(CP_UTF8, 0,w,-1,nullptr,0,nullptr,nullptr);
    
}
