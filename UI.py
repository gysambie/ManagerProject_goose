import webview
import subprocess
import os
from pathlib import Path
import json

MODULES_DIR  = Path(__file__).parent / "modules"
REQUIRED_MODULES = [
    "find_file.exe"
]
def check_modules():
    missing_modules = []
    
    for module_name in REQUIRED_MODULES:
        module_path = MODULES_DIR / module_name
        
        # Проверяем, что файл существует и это именно файл, а не папка
        if not module_path.is_file():
            missing_modules.append(module_name)
            
    if missing_modules:
        print(f"ERROR no find modules: {', '.join(missing_modules)}")
        return False
    return True
class Api:
    def ofWinodw(self):
        webview.windows[0].destroy()
    
    def run_creator(self,exe_path,project_name):
        cmd= [exe_path,project_name]
        try:
            result = subprocess.run(cmd, cwd=os.path.dirname(exe_path))
            return result.returncode ==0;
        except Exception as e:
            print("Ошибка запуска")
            return False
    def openFileSetting(self):
        try:            
            with open(".filesTXT/settings.json","r", encoding="utf-8")as file:

                loaded=json.load(file);

                return loaded
        except FileNotFoundError:
            subprocess.run([str("modules/creat_saves_FILE.exe"), "2", str(".filesTXT/settings.json")])
            with open(".filesTXT/settings.json","r", encoding="utf-8")as file:
            
                loaded=json.load(file);
            
                return loaded

    def openCPPcreateproject(self, p1, name, type, p4):
        
        result = subprocess.run([str("modules/create_project.exe"), str(p1), str(name), str(type), str(p4)], capture_output=True,text=True,encoding="utf-8")
        print("create project  name: ",name,"  type: ",type)
        return result.stdout.splitlines()
    def openJSON(self, path):
        with open(path, "r", encoding="utf-8") as f:
            return json.load(f)
    def delete(self, ptch):
        subprocess.run([str("modules/delete_file.exe"),"2",str(ptch)]);

    def startOpenFileShow(self,TypeName, Path):
        paaa=Path,R"\main.",TypeName
        print(paaa)
        print(paaa)

        subprocess.run([str("modules/open_menu_open_file.exe"),"2",str(paaa) ])
    def saveJSON(self, path, data):
        with open(path, "w", encoding="utf-8") as f:
            json.dump(data, f, ensure_ascii=False, indent=4)
        return True
    def OpenIDE(self, pathProject):
        subprocess.Popen([str("modules/run_ide.exe"), "2", str(pathProject)])



if __name__ == "__main__":
    check_modules()


api = Api()
data = api.openFileSetting()
subprocess.Popen([str("modules/find_file.exe"), "2",str(api.openJSON(".filesTXT/settings.json")["path_project"])])
subprocess.Popen([str("modules/find_all_theme_s.exe"), "2",data["path_project"]])

webview.create_window('projectManager','UI_main.html', width=900,height=600, js_api=api ,frameless=True)
webview.start(debug=True)