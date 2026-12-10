import webview
import subprocess
import os
from pathlib import Path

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
    def run_creator(self,exe_path,project_name):
        cmd= [exe_path,project_name]
        try:
            result = subprocess.run(cmd, cwd=os.path.dirname(exe_path))
            return result.returncode ==0;
        except Exception as e:
            print("Ошибка запуска")
            return False
if __name__ == "__main__":
    check_modules()
api = Api()
subprocess.Popen([str("modules/find_file.exe"), "2","projects"])
webview.create_window('projectManager','UI_main.html', width=900,height=600)
webview.start()