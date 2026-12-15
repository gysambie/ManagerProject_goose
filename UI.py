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
        webview.winodws[0].destroy()
    
    def run_creator(self,exe_path,project_name):
        cmd= [exe_path,project_name]
        try:
            result = subprocess.run(cmd, cwd=os.path.dirname(exe_path))
            return result.returncode ==0;
        except Exception as e:
            print("Ошибка запуска")
            return False
    def openFileSetting(self):
        with open(".filesTXT/settings.json","r", encoding="utf-8")as file:
            loaded=json.load(file);
            return loaded
    def openCPPcreateproject(self,name, type):
        
        result = subprocess.run([str("modules/create_project.exe"), "2",str(name),str(type)], capture_output=True,text=True,encoding="utf-8")
        print("create project  name: ",name,"  type: ",type)
        return result.stdout.splitlines()
    def openJSON(self):
        with open(".filesTXT/allfilepath.json", "r", encoding="utf-8") as f:
            return json.load(f)
    def delete(self, ptch):
        subprocess.run([str("modules/delete_file.exe"),"2",str(ptch)]);



if __name__ == "__main__":
    check_modules()


api = Api()
data = api.openFileSetting()
subprocess.Popen([str("modules/find_file.exe"), "2",data["path_project"]])
webview.create_window('projectManager','UI_main.html', width=900,height=600, js_api=api ,frameless=True)
webview.start(debug=True)