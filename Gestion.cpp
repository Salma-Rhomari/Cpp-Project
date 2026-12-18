#include <iostream>
using namespace std;
#include <cstdlib>
#include "Gestion.h"


//Pour la classe Date
//Constructeur par defaut
Date::Date() {
    annee = 2000;
    mois = 1;
    jour = 1;
}
//Constructeur avec parametres
Date::Date(int annee, int mois, int jour) {
    this->annee = annee;
    this->mois = mois;
    this->jour = jour;
}
//Getters qui retournent l'attribut
int Date::getAnnee() const {
    return annee;
}
int Date::getMois() const {
    return mois;
}
int Date::getJour() const {
    return jour;
}

//Surcharge
Date Date::operator+(int jour) const {
    Date copie = *this;
    copie.jour = copie.jour + jour;
    while (copie.jour > 30) {
        copie.jour = copie.jour - 30;
        copie.mois++;
    }
    while (copie.mois > 12) {
        copie.mois = copie.mois - 12;
        copie.annee++;
    }
    return copie;
}

bool Date::operator==(const Date& d) const {
    return(annee == d.annee && mois == d.mois && jour == d.jour);
}

ostream& operator<<(ostream& os, const Date& d) {
    os << d.jour << "/" << d.mois << "/" << d.annee;
    return os;
}

//Pour la classe Professeur
Professeur::Professeur() {
    nom = "";
    specialisation = "";
    exp_ann = 0;
}
Professeur::Professeur(string nom, string specialisation, int exp_ann) {
    this->nom = nom;
    this->specialisation = specialisation;
    this->exp_ann = exp_ann;
}
//Getters
string Professeur::getNom() const {
    return nom;
}
string Professeur::getSpecialisation() const {
    return specialisation;
}
int Professeur::getExp_ann() const {
    return exp_ann;
}
//Surcharge de l'operateur ==
bool Professeur::operator==(const Professeur& p) const {
    return (nom == p.nom);
}
ostream& operator<<(ostream& os, const Professeur& p) {
    os << "Nom : " << p.nom << ",specialisation : " << p.specialisation << ",exp_ann : " << p.exp_ann;
    return os;
}

//Pour la table cours

Cours::Cours() {
    nom_cours = "";
    enseignant = "";
}
Cours::Cours(string nom_cours, string enseignant, vector<string> etudiantsInscrits, Date date_debut) {
    this->nom_cours = nom_cours;
    this->enseignant = enseignant;
    this->etudiantsInscrits = etudiantsInscrits;
    this->date_debut = date_debut;
}
//Getters
string Cours::getNom_cours() const {
    return nom_cours;
}
string Cours::getEnseignant() const {
    return enseignant;
}
vector<string> Cours::getEtudiantsInscrits() const{
    return etudiantsInscrits;
}
Date Cours::getDate_debut() const {
    return date_debut;
}
//surcharge de l'operateur
bool Cours::operator==(const Cours& c) const {
    return (nom_cours == c.nom_cours);
}

ostream& operator<<(ostream& os, const Cours& c) {
    os << "nom_cours : " << c.nom_cours << ",enseignant : " << c.enseignant << ",etudiantsInscrits : " << c.etudiantsInscrits.size() << ",date_debut : " << c.date_debut;
    return os;
}

bool Cours::ajouterEtudiant(const string& nom) {
    for (int i =0; i < etudiantsInscrits.size(); i++){
        if (etudiantsInscrits[i] == nom) {
            return false;
        }
    }
    etudiantsInscrits.push_back(nom);
    return true;

}

void Cours::afficherEtudiants() const {
    for (int i = 0; i < etudiantsInscrits.size(); i++) {
        cout << etudiantsInscrits[i] << endl;
    }
}

bool Cours::estAssigne(const Professeur& p) const {
    return (enseignant == p.getNom());
}


Ecole::Ecole() {
    nom_ecole = "";
}

Ecole::Ecole(string nom_ecole, vector<Cours> cours, vector<Professeur> professeurs) {
    this->nom_ecole = nom_ecole;
    this->cours = cours;
    this->professeurs = professeurs;
}

//Getters
string Ecole::getNom_ecole() const {
    return nom_ecole;
}
vector<Cours> Ecole::getCours() const {
    return cours;
}
vector<Professeur> Ecole::getProfesseurs() const {
    return professeurs;
}

//Surcharge des operateurs
ostream& operator<<(ostream& os, const Ecole& e) {
    os << "nom_ecole : " << e.nom_ecole << ",cours : " << e.cours.size() << ",professeurs : " << e.professeurs.size();
    return os;
}

bool Ecole::ajouterCours(const Cours& c) {
    for (int i = 0; i < cours.size(); i++) {
        if (cours[i] == c) {
            return false;
        }
    }
    cours.push_back(c);
    return true;
}

bool Ecole::ajouterProfesseur(const Professeur& p) {
    for (int i = 0; i < professeurs.size(); i++) {
        if (professeurs[i] == p) {
            return false;
        }
    }
    professeurs.push_back(p);
    return true;
}


void Ecole::afficherCours() const {
    cout << "Cours :" << endl;
    for (int i = 0; i < cours.size(); i++) {
        cout << cours[i] << endl;
    }

    cout << "Professeurs :" << endl;
    for (int i = 0; i < professeurs.size(); i++) {
        cout << professeurs[i] << endl;
    }

}

int Ecole::nombreTotalEtudiants() const {
    int total = 0;
    for (int i = 0; i < cours.size(); i++) {
        total = total + cours[i].getEtudiantsInscrits().size();
    }
    return total;
}

bool Ecole::supprimerCours(const Cours& c) {
    for (int i = 0; i < cours.size(); i++) {
        if (cours[i] == c) {
            cours.erase(cours.begin() + i);
            return true;
        }
    }
    return false;
}

void Ecole::afficherProfMoinsDe10Ans() const {
    for (int i =0; i < professeurs.size(); i++) {
        if (professeurs[i].getExp_ann() < 10) {
            cout << professeurs[i] << endl;
        }
    }
}

bool Ecole::verifierDispo(const Professeur& p, const Date& d) const {
    for (int i = 0; i < cours.size(); i++) {
        if (cours[i].estAssigne(p) && cours[i].getDate_debut() == d) {
            return false;   // le prof a déjà un cours à cette date
        }
    }
    return true;
}

void Ecole::afficherCousrPlusEtudiants() const {
    if (cours.size() == 0) {
        cout << "Aucun cours dans l'école." << endl;
        return;
    }
    int indiceMax = 0;
    for (int i = 1; i < cours.size(); i++) {
        if (cours[i].getEtudiantsInscrits().size() > cours[indiceMax].getEtudiantsInscrits().size()) {
            indiceMax = i;
        }
    }
    cout << cours[indiceMax] << endl;
}