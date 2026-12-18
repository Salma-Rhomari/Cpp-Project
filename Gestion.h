#ifndef GESTION_H
#define GESTION_H

#include <string>
using namespace std;
#include <iostream>
#include <vector>

class Date {
private:
    int annee;
    int mois;
    int jour; 

public:
    //Constructeurs (surcharge)
    Date();
    Date(int annee, int mois, int jour);
    
    //Getters
    int getJour() const;
    int getAnnee() const;
    int getMois() const;

    //Surcharge d'operateurs (methodes membres)
    Date operator+(int jour) const; //Ajouter un nombre de jours
    bool operator==(const Date& d) const; //comaprer deux dates 

    //Surcharge d'operateurs (fonctions amies)
    friend ostream& operator<<(ostream& os, const Date& d);  //afficher les infos de la date
};


class Professeur {
private:
    string nom;
    string specialisation;
    int exp_ann;

public:
    Professeur();
    Professeur(string nom, string specialsation, int exp_ann);

    //getters
    string getNom() const;
    string getSpecialisation() const;
    int getExp_ann() const;

    //Surcharge d'operateurs (methodes membres)
    bool operator==(const Professeur& p) const;
    friend ostream& operator<<(ostream& os, const Professeur& p);
};

class Cours {
private:
    string nom_cours;
    string enseignant;
    vector<string> etudiantsInscrits;
    Date date_debut;

public:

    //Contructeurs
    Cours();
    Cours(string nom_cours, string enseignant, vector<string> etudiantsInscrits, Date date_debut);

    //Getters
    string getNom_cours() const;
    string getEnseignant() const;
    vector<string> getEtudiantsInscrits() const;
    Date getDate_debut() const;

    //Surcharge d'operateurs
    bool operator==(const Cours& c) const;        //comparer deux cours
    friend ostream& operator<<(ostream& os, const Cours& c);

    //Methodes
    bool ajouterEtudiant(const string& nom);         //ajouter s'il n'existe pas deja
    void afficherEtudiants() const;  
    bool estAssigne(const Professeur& p) const;        //afficher les etudiants


};

class Ecole {

private:
    string nom_ecole;
    vector<Cours> cours;
    vector<Professeur> professeurs;

public:
    Ecole();
    Ecole(string nom_ecole, vector<Cours> cours, vector<Professeur> professeurs);

    //getters
    string getNom_ecole() const;
    vector<Cours> getCours() const;
    vector<Professeur> getProfesseurs() const;
     
    // Surcharge d'operateurs
    friend ostream& operator<<(ostream& os, const Ecole& e);

    //methodes
    bool ajouterCours(const Cours& c);
    bool ajouterProfesseur(const Professeur& p);
    void afficherCours() const;
    int nombreTotalEtudiants() const;
    bool supprimerCours(const Cours& c);
    void afficherProfMoinsDe10Ans() const;
    bool verifierDispo(const Professeur& p, const Date& d) const;
    void afficherCousrPlusEtudiants() const;
};

#endif