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
cards_project.addEventListener('click',(event)=>{
    if(event.target.classList.contains('open_file')){
        const card=event.target.closest('.project-card');
        const path_text=card.querySelector('.path').textContent;
        console.log("путь к файлу: ",path_text);
        alert(path_text);
    }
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

document.getElementById("btn_creat").addEventListener('click',()=>{
    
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
        window.pywebview.api.openCPPcreateproject(nameText, TypeProject);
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