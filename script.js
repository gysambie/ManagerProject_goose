

const but_creat = document.getElementById("but_creat");
const modal = document.getElementById("modal-new");
const out_creat = document.getElementById("btn-cancel");
const open_po = document.getElementById("open_po");
const exit_po=document.getElementById("btn-about-x");
const menu_po = document.getElementById("modal_po");
const prodject_menu = document.getElementById("projects-list");
const cards_project = document.querySelector('.projects-list');
const but_ok_create_project = document.getElementById("btn_creat");





let jsonfile;
FILE_PATH = ".filesTXT/allfilepath.json";
document.getElementById("iput_path_projecekt_asd").addEventListener('input',()=>{
    document.getElementById("but_save").style.display="flex";
});

async function setthemeSetting(){
    const settings = await window.pywebview.api.openJSON(".filesTXT/settings.json");
    document.getElementById("iput_path_asd").value=settings.path_IDE;
    document.getElementById("iput_path_projecekt_asd").value=settings.path_project;
   const jsonSettings= await window.pywebview.api.openJSON(".filesTXT/settings.json");
   const name = jsonSettings.on_theme || "theme-cyberpunk";
   document.querySelector("#theme-style").href = `themes/${name}.css`;
   document.querySelector("#on_theme").textContent = `Тема: ${name}`;
   

}
async function setsettings(thema) {
    const setting = await window.pywebview.api.openJSON(".filesTXT/settings.json");
    setting["on_theme"] = thema;
    window.pywebview.api.saveJSON(".filesTXT/settings.json", setting);    
}

document.querySelector("#muni_card_theme").addEventListener('click',(event)=>{
    if (event.target.classList.contains('open_file_css')) {
        const card = event.target.closest(".card_theme");
        const label = card.querySelector("#path_theme");
        const name = label.getAttribute("value") || label.value || label.textContent.trim();

    
        document.querySelector("#on_theme").textContent = `Тема: ${name}`;

    
        const themeLink = document.querySelector("#theme-style");
        themeLink.href = name.endsWith(".css") ? name : `themes/${name}.css`;
        setsettings(name);
    }
});
document.getElementById("iput_path_asd").addEventListener('input', ()=>{
    document.getElementById("but_save").style.display="flex";
});



async function createThemecard() {
    
    const allThememasiv= await window.pywebview.api.openJSON(".filesTXT/allthemepath.json");
    for(let i=0;i<allThememasiv.length;i++){
        const newcard= document.createElement("div");
        document.querySelector("#muni_card_theme").appendChild(newcard);
        newcard.className ="card_theme";
        newcard.style="padding: 5px; align-items: center; background: rgb(49, 49, 49); outline: 1px solid rgb(129, 129, 129); border-radius: 15px; height: 80px; width: 300px; margin: 10px; display: flex; flex-direction: row; gap: 5px;";
        newcard.innerHTML=`
            <div class="box_style" style="outline: 1px rgb(114, 114, 114);">

            </div>
            <label id="path_theme" style="font-family: Arial, Helvetica, sans-serif; color: rgb(255, 255, 255);margin-left: 60px; ">${allThememasiv[i]["name"]}</label>
            <button style="margin-left: 6px;" class="but_yes open_file_css">✔️</button>




    
    
        `;

    }
}
window.addEventListener("pywebviewready", setthemeSetting);
window.addEventListener('pywebviewready',createThemecard);
cards_project.addEventListener('click',(event)=>{
    if(event.target.classList.contains('open_file')){
        const card=event.target.closest('.project-card');
        const path_text=card.querySelector('.path').textContent;
        const type=card.querySelector(".project-icon");
        window.pywebview.api.OpenIDE(path_text);
    }
    if(event.target.classList.contains('delete_file')){

        console.log("delite");
        const car = event.target.closest('.project-card');
        const path= car.querySelector("#namePath #path").textContent;
        console.log(path);
        window.pywebview.api.delete(path)
        car.remove();
    }
});



window.add
function addNewProject(name, type,path){
    const calassAddProject=document.getElementById("project-list-all");
    const div = document.createElement("div");

    div.className="project-card";

    div.innerHTML=`
        
        <div style="font-size:15px;" class="project-icon">
            ${type}
        </div>
        <div id="namePath" style="display:flex; flex-direction:column; gap:10px;">
            <span class="project-name">${name}</span>
            <span id="path" style="font-size: 10px; color: rgb(68, 68, 68);" class="project-name path">${path}</span>
        </div>
        <div style=" display:flex;flex-direction:row; gap:1px; padding: 1px;">
            <button style=" margin: 0 0 13px;" class="btn-orange open_file">📂</button>
            <button  style=" margin: 0 0 20px;" class="btn-orange delete_file">🗑️</button>

                        
        </div>
       
    
    `;
    calassAddProject.appendChild(div);
                
}


async function addAllProjectStartFile() {
    const allprojects = await window.pywebview.api.openJSON(".filesTXT/allfilepath.json");

    for (let i = 0; i < allprojects.length; i++) {
        addNewProject(allprojects[i][2], allprojects[i][0], allprojects[i][1]);
    }
}
window.addEventListener('pywebviewready', addAllProjectStartFile);

async function set_paramtr_for_IDE(path_ide) {
    const settings= await window.pywebview.api.openFileSetting();
    settings["path_IDE"] = path_ide;
    window.pywebview.api.saveJSON(".filesTXT/settings.json", settings);
}
async function set_paramtr_for_project_path(path_project) {
    const settings= await window.pywebview.api.openJSON(".filesTXT/settings.json");
    settings.path_project = path_project;
    window.pywebview.api.saveJSON(".filesTXT/settings.json", settings);
}
document.getElementById("but_save").addEventListener('click', async()=>{
    const path = document.getElementById("iput_path_asd").value.trim();
    const path2 = document.getElementById("iput_path_projecekt_asd").value.trim();

    set_paramtr_for_IDE(path);
    set_paramtr_for_project_path(path2);
    

});

function playAnim(el, type) {
    if (type === "open") {
        el.style.display = "flex";
        el.style.transform = "scale(0.1)";
        setTimeout(() => {
            el.style.transform = "scale(1)";
        }, 10); 
    } 
    else if (type === "close") {
        el.style.transform = "scale(0.1)";
        setTimeout(() => {
            el.style.display = "none";
            el.style.transform = "scale(1)";
        }, 350);
    } 
    else if (type === "error") {
        el.style.border = "2px solid red";
        el.style.boxShadow = "0 0 15px red";
    } 
    else if (type === "success") {
        el.style.border = "2px solid green";
        el.style.boxShadow = "0 0 15px green";
    }
    
}
document.getElementById("btn_settings").addEventListener('click', ()=>{
    const menu_settings=document.getElementById("menu_settings");
    menu_settings.style.display= "flex";

});
document.getElementById("out_menu_settings").addEventListener('click', ()=>{
    const menu_settings=document.getElementById("menu_settings");
    menu_settings.style.display= "none";
    document.getElementById("but_save").style.display="none";
});
document.getElementById("btn_creat").addEventListener('click',async()=>{
    
    const textimput= document.getElementById("input-name");
    const TypeProject= document.getElementById("select-lang").value;
    const nameText= textimput.value.trim();
    const menu = document.getElementById("modal-new");
    if(nameText===""){
        textimput.style.border= "2px solid red";
        textimput.style.boxShadow="0 0 15px red";

        
    }
    else{
        textimput.style.border = "2px solid green";
        textimput.style.boxShadow="0 0 15px green";
        setTimeout(()=>{
            console.log("name project new: ", nameText);
            console.log("Type project new: ", TypeProject);
            menu.style.transform="scale(10%)";
            
            
            textimput.style.border = "none";
            textimput.style.boxShadow="none";
            
            

        }, 600);
        let Allinfpath= await window.pywebview.api.openCPPcreateproject("2", nameText, TypeProject, "g");
        if(Allinfpath && Allinfpath.length >= 3){
            addNewProject(Allinfpath[0],Allinfpath[1],Allinfpath[2]);
        }
        else{
            console.log("ERROR");
        }
            setTimeout(()=>{menu.style.display = 'none';menu.style.transform="scale(100%)";},700)
        textimput.value = "";
        
    }
    


});

but_creat.addEventListener('click', () =>{
    
    playAnim(document.getElementById("modal-new"), "open");
});
out_creat.addEventListener('click', () =>{
   
    document.getElementById("input-name").value="";
    
    playAnim(document.getElementById("modal-new"), "close");
     document.getElementById("input-name").style.boxShadow="none";
      document.getElementById("input-name").style.border="none";
});
open_po.addEventListener('click', () =>{
    playAnim(menu_po ,"open");
    
    
});
exit_po.addEventListener('click', () =>{
   
    playAnim(menu_po ,"close");

});
const but= document.querySelector(".delete_file");
if(but){
    but.addEventListener ('click', ()=>{
        const csd= document.querySelector(".delete_file");
        if(csd){
            console.log("delite");
            csd.parentElement.parentElement.remove();
        }    
    });
}