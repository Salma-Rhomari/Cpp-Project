#include <iostream>
#include <string>
#include <vector>
#include "Gestion.h"
using namespace std;

// ===== Une fonction par question =====

// Date : +, ==, <<
void testerDate() {
    Date d1(2026, 1, 25);
    Date d2(2026, 1, 25);
    Date d3 = d1 + 40;
    cout << "d1 = " << d1 << endl;
    cout << "d1 + 40 jours = " << d3 << endl;
    cout << "d1 == d2 ? " << (d1 == d2 ? "oui" : "non") << endl;
    cout << "d1 == d3 ? " << (d1 == d3 ? "oui" : "non") << endl;
}

// Professeur : ==, <<
void testerProfesseur(const Professeur& a, const Professeur& b) {
    cout << a << endl;
    cout << b << endl;
    cout << "a == b ? " << (a == b ? "oui" : "non") << endl;
    cout << "a == a ? " << (a == a ? "oui" : "non") << endl;
}

// Cours : ==, <<
void testerCours(const Cours& a, const Cours& b) {
    cout << a << endl;
    cout << b << endl;
    cout << "a == b ? " << (a == b ? "oui" : "non") << endl;
    cout << "a == a ? " << (a == a ? "oui" : "non") << endl;
}

// Cours : ajouter un etudiant (sans doublon)
void ajouterEtudiantCours(Cours& c) {
    string nom;
    cout << "Nom de l'etudiant : ";
    cin >> nom;
    if (c.ajouterEtudiant(nom))
        cout << "Etudiant ajoute." << endl;
    else
        cout << "Cet etudiant est deja inscrit." << endl;
}

// Q4 : professeur assigne a un cours
void testerAssignation(const Cours& c, const Professeur& p) {
    if (c.estAssigne(p))
        cout << p.getNom() << " est assigne au cours " << c.getNom_cours() << endl;
    else
        cout << p.getNom() << " n'est PAS assigne au cours " << c.getNom_cours() << endl;
}

// Q5 : afficher les etudiants d'un cours
void afficherEtudiantsCours(const Cours& c) {
    cout << "Etudiants inscrits a " << c.getNom_cours() << " :" << endl;
    c.afficherEtudiants();
}

// Ecole : ajouter cours / professeur (doublons)
void testerAjouts(Ecole& e, const Cours& c, const Professeur& p) {
    cout << "Ajout d'un cours deja present : ";
    cout << (e.ajouterCours(c) ? "ajoute" : "existe deja") << endl;
    cout << "Ajout d'un professeur deja present : ";
    cout << (e.ajouterProfesseur(p) ? "ajoute" : "existe deja") << endl;

    Professeur nouveau("Zahidi", "Algorithmique", 3);
    cout << "Ajout d'un nouveau professeur : ";
    cout << (e.ajouterProfesseur(nouveau) ? "ajoute" : "existe deja") << endl;
}

// Ecole : supprimer un cours
void testerSuppression(Ecole& e, const Cours& existant) {
    Cours inexistant("Cours fantome", "Personne", vector<string>(), Date());
    cout << "Suppression d'un cours existant : ";
    cout << (e.supprimerCours(existant) ? "supprime" : "introuvable") << endl;
    cout << "Suppression d'un cours inexistant : ";
    cout << (e.supprimerCours(inexistant) ? "supprime" : "introuvable") << endl;
}

// Q7 : disponibilite d'un professeur a une date
void testerDispo(const Ecole& e, const Professeur& p) {
    Date occupee(2026, 9, 1);
    Date libre(2026, 12, 15);
    cout << p.getNom() << " dispo le " << occupee << " ? "
         << (e.verifierDispo(p, occupee) ? "oui" : "non") << endl;
    cout << p.getNom() << " dispo le " << libre << " ? "
         << (e.verifierDispo(p, libre) ? "oui" : "non") << endl;
}

// Q9 : cours avec le plus d'etudiants (+ test ecole vide)
void testerPlusEtudiants(const Ecole& e) {
    cout << "Cours avec le plus d'etudiants :" << endl;
    e.afficherCousrPlusEtudiants();
    Ecole vide("Ecole vide", vector<Cours>(), vector<Professeur>());
    cout << "Test avec une ecole vide :" << endl;
    vide.afficherCousrPlusEtudiants();
}

// ===== Programme principal =====

int main() {
    // Professeurs
    Professeur p1("Alami", "Informatique", 12);
    Professeur p2("Benani", "Reseaux", 5);
    Professeur p3("Chraibi", "Maths", 20);
    Professeur p4("Daoudi", "Statistiques", 8);

    // Dates
    Date d1(2026, 9, 1);
    Date d2(2026, 10, 15);

    // Cours (c1 et c2 : meme prof et meme date -> pour tester verifierDispo)
    Cours c1("POO", "Alami", vector<string>{"Salma", "Ali", "Sara", "Omar"}, d1);
    Cours c2("Algo", "Alami", vector<string>{"Sara", "Youssef"}, d1);
    Cours c3("Reseaux", "Benani", vector<string>{"Ali"}, d2);

    // Ecole (constructeur a 3 parametres, remplie ensuite)
    Ecole ecole("EMSI", vector<Cours>(), vector<Professeur>());
    ecole.ajouterProfesseur(p1);
    ecole.ajouterProfesseur(p2);
    ecole.ajouterProfesseur(p3);
    ecole.ajouterProfesseur(p4);
    ecole.ajouterCours(c1);
    ecole.ajouterCours(c2);
    ecole.ajouterCours(c3);

    int choix;
    do {
        cout << "\n===== MENU =====" << endl;
        cout << "1.  Tester Date (+, ==, <<)" << endl;
        cout << "2.  Tester Professeur (==, <<)" << endl;
        cout << "3.  Tester Cours (==, <<)" << endl;
        cout << "4.  Ajouter un etudiant au cours POO" << endl;
        cout << "5.  Q4 : professeur assigne a un cours ?" << endl;
        cout << "6.  Q5 : afficher les etudiants d'un cours" << endl;
        cout << "7.  Ajouter cours / professeur (doublons)" << endl;
        cout << "8.  Afficher tous les cours et professeurs" << endl;
        cout << "9.  Q8 : nombre total d'etudiants" << endl;
        cout << "10. Supprimer un cours" << endl;
        cout << "11. Q6 : professeurs avec moins de 10 ans d'experience" << endl;
        cout << "12. Q7 : professeur disponible a une date ?" << endl;
        cout << "13. Q9 : cours avec le plus d'etudiants" << endl;
        cout << "14. Afficher l'ecole (<<)" << endl;
        cout << "0.  Quitter" << endl;
        cout << "Choix : ";
        if (!(cin >> choix)) {          // saisie non numerique
            cin.clear();
            cin.ignore(1000, '\n');
            choix = -1;
        }
        cout << endl;

        switch (choix) {
        case 1:  testerDate(); break;
        case 2:  testerProfesseur(p1, p2); break;
        case 3:  testerCours(c1, c2); break;
        case 4:
            ajouterEtudiantCours(c1);
            ecole.supprimerCours(c1);   // l'ecole stocke des copies : on remplace c1
            ecole.ajouterCours(c1);
            break;
        case 5:
            testerAssignation(c1, p1);
            testerAssignation(c1, p2);
            break;
        case 6:  afficherEtudiantsCours(c1); break;
        case 7:  testerAjouts(ecole, c1, p1); break;
        case 8:  ecole.afficherCours(); break;
        case 9:
            cout << "Total d'etudiants : " << ecole.nombreTotalEtudiants() << endl;
            break;
        case 10: testerSuppression(ecole, c3); break;
        case 11: ecole.afficherProfMoinsDe10Ans(); break;
        case 12: testerDispo(ecole, p1); break;
        case 13: testerPlusEtudiants(ecole); break;
        case 14: cout << ecole << endl; break;
        case 0:  cout << "Au revoir." << endl; break;
        default: cout << "Choix invalide." << endl;
        }
    } while (choix != 0);

    return 0;
}