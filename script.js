const but_creat = document.getElementById("but_creat");
const modal = document.getElementById("modal-new");
const out_creat = document.getElementById("btn-cancel");
const open_po = document.getElementById("open_po");
const exit_po=document.getElementById("btn-about-x");
const menu_po = document.getElementById("modal_po");

const cards_project = document.querySelector('.projects-list');

cards_project.addEventListener('click',(event)=>{
    if(event.target.classList.contains('open_file')){
        const card=event.target.closest('.project-card');
        const path_text=card.querySelector('.path').textContent;
        console.log("путь к файлу: ",path_text);
        alert(path_text);
    }
});


but_creat.addEventListener('click', () =>{
    modal.style.display = 'flex';
});
out_creat.addEventListener('click', () =>{
    modal.style.display= 'none';
});
open_po.addEventListener('click', () =>{
    menu_po.style.display='flex';
});
exit_po.addEventListener('click', () =>{
    menu_po.style.display='none';
});