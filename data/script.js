const state = document.getElementById("state");
const card = document.querySelector(".card");

function envoyer(address) {
    fetch(address, {
        method: "POST"
    })
        .then ((response) => {
            if(!response.ok) {
                throw new Error(`Erreur HTTP : ${response.status}`);
            }
            lireEtat();
        })
        .catch((erreur) => {
            console.error(erreur);
        })  
}

function lireEtat() {
    fetch("/state")
        .then ((response) => {
            if(!response.ok) {
                throw new Error(`Erreur HTTP : ${response.status}`);
            }
            return response.text();
        })
        .then((texte) => {
            state.textContent = texte;
            card.classList.toggle("on",texte === "ON");
        })
        .catch((erreur) => {
            console.error(erreur);
        })  
}

document.getElementById("btn-on").addEventListener("click", (event) => { envoyer("/ledon")});
document.getElementById("btn-off").addEventListener("click", (event) => { envoyer("/ledoff")});

lireEtat();

