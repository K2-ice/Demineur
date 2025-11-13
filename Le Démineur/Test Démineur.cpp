//#include <iostream>   // Pour cout et cin
//#include <cstdlib>    // Pour rand() et srand()
//#include <ctime>      // Pour time(), utilisé pour initialiser la graine aléatoire
// 
// 
// 
// 
//using namespace std;
//

// ENUMÉRATION DES MODES

// 
//enum Mode { Facile, Moyen, Difficile }; // Définit trois niveaux de difficulté
//
//
//// DÉFINITION DES PARAMÈTRES DU JEU
//
//void ParamMode(Mode lvl, int& lignes, int& colonnes, int& bombes) {
// 
//    // Affecte la taille de la grille et le nombre de bombes selon le niveau choisi
// 
//    switch (lvl) {
//    case Facile:   lignes = 9;  colonnes = 9;  bombes = 12; break;
//    case Moyen:    lignes = 16; colonnes = 16; bombes = 38; break;
//    case Difficile:lignes = 30; colonnes = 16; bombes = 72; break;
//    }
//}
//
//
//// COMPTE LES BOMBES AUTOUR D’UNE CASE
//
//int CompteBombesAutour(int** board, int i, int j, int lignes, int colonnes) {
//    int count = 0; // Compteur de bombes autour
// 
//    for (int x = i - 1; x <= i + 1; x++)            // Parcourt les lignes voisines
// 
//        for (int y = j - 1; y <= j + 1; y++)        // Parcourt les colonnes voisines
// 
// 
//            if (x >= 0 && x < lignes && y >= 0 && y < colonnes) // Vérifie que la case est dans la grille
// 
//                if (board[x][y] == -1) count++;           // Si bombe, incrémente le compteur
//    return count; // Retourne le nombre de bombes autour
//}
// 
// 
// //RÉVÉLATION AUTOMATIQUE DES CASES VIDES
// 
//void RevealZoneVide(int** board, int** visible, int i, int j, int lignes, int colonnes) {
// 
//    if (i < 0 || i >= lignes || j < 0 || j >= colonnes) return; // Hors limites, on arrête
// 
//    if (visible[i][j] == 1 || visible[i][j] == 2) return;   // Déjà révélée ou drapeau, on arrête
// 
//
//    visible[i][j] = 1; // Marque la case comme révélée
// 
//
//    // Si aucune bombe autour, on révèle les cases voisines
// 
//    if (CompteBombesAutour(board, i, j, lignes, colonnes) == 0) {
//        for (int x = i - 1; x <= i + 1; x++) {
// 
//            for (int y = j - 1; y <= j + 1; y++) {
//                if (!(x == i && y == j)) RevealZoneVide(board, visible, x, y, lignes, co
// lonnes); // Appel récursif
//            }
//        }
//    }
//}
//
//
//// AFFICHAGE DE LA GRILLE
//
//void print(int** board, int** visible, int lignes, int colonnes, bool perdu = false) {
// 
//    cout << "   "; // Décalage pour les numéros de colonnes
// 
//    for (int j = 0; j < colonnes; j++) {
// 
//        if (j + 1 < 10) cout << "  " << j + 1 << " "; // Colonnes 1 à 9
// 
//        else cout << " " << j + 1 << " ";       // Colonnes >= 10
//    }
//    cout << endl;
//
//    for (int i = 0; i < lignes; i++) {
//        if (i + 1 < 10) cout << " " << i + 1 << " "; // Lignes 1 à 9
//        else cout << i + 1 << " ";              // Lignes >=10
//
//        for (int j = 0; j < colonnes; j++) {
//            if (visible[i][j] == 2) cout << "[F]";           // Drapeau
// 
//            else if (visible[i][j] == 1) {                    // Case révélée
// 
//                if (board[i][j] == -1) cout << "[*]";        // Bombe
// 
//                else {
//                    int n = CompteBombesAutour(board, i, j, lignes, colonnes); // Nombre de bombes autour
//                    if (n == 0) cout << "   ";                // Case vide
// 
//                    else cout << " " << n << " ";         // Affiche le chiffre
// 
//                }
//            }
//            else {
//                if (perdu && board[i][j] == -1) cout << "[*]"; // Affiche bombes si perdu
//                else cout << "[ ]";                         // Case cachée
//            }
//            cout << " "; // Espace entre cases
//        }
//        cout << endl;
//    }
//    cout << endl;
//}
//
//
//// PLACEMENT ALÉATOIRE DES BOMBES
//
//void PlaceBombs(int** board, int lignes, int colonnes, int bombes) {
// 
//    srand((unsigned)time(0)); // Initialise la graine aléatoire
// 
//    int placed = 0;              // Compteur de bombes placées
//    while (placed < bombes) {
//        int i = rand() % lignes;   // Ligne aléatoire
// 
//        int j = rand() % colonnes; // Colonne aléatoire
// 
//        if (board[i][j] != -1) {  // Si pas déjà une bombe
// 
// 
//            board[i][j] = -1;   // Place la bombe
//            placed++;          // Incrémente le compteur
// 
//        }
//    }
//}
//
//
//// TEST DE VICTOIRE
//
//bool CheckVictory(int** board, int** visible, int lignes, int colonnes) {
//    for (int i = 0; i < lignes; i++) {
//        for (int j = 0; j < colonnes; j++) {
//            if (board[i][j] != -1 && visible[i][j] != 1) return false; // Il reste des cases sûres
//        }
//    }
//    return true; // Toutes les cases sûres révélées
//}
//
//
//// SÉLECTION D’UNE CASE
//
//bool Select(int i, int j, int** board, int** visible, int lignes, int colonnes) {
// 
// 
//    if (board[i][j] == -1) {
//        cout << "BOOM !!! Vous avez choisi une bombe. GAME OVER." << endl;
// 
//        return true; // Partie perdue
// 
//    }
//    RevealZoneVide(board, visible, i, j, lignes, colonnes); // Révélation
//    return false; // Pas perdu
//}
//
//
//// MARQUER / DÉMARQUER UN DRAPEAU
//
//void Flag(int i, int j, int** visible) {
// 
//    if (visible[i][j] == 2) visible[i][j] = 0; // Retire le drapeau
// 
//    else visible[i][j] = 2;                 // Pose le drapeau
//}
//// PROGRAMME PRINCIPAL
//int main() {
//    bool rejouer = true; // Permet de relancer le jeu
//
//    while (rejouer) {
//        int choice, lignes, colonnes, bombes;
//        Mode niveaux;
//
//        // Choix du niveau
//        cout << endl << "=== CHOISISSEZ LA DIFFICULTE ===" << endl;
// 
//        cout << "[1] Facile" << endl << "[2] Moyen" << endl << "[3] Difficile" << endl;
//        cout << "Votre choix : ";
//        cin >> choice;
//        while (choice < 1 || choice>3) { cout << "Choix invalide : "; cin >> choice; }
//
//        if (choice == 1) niveaux = Facile;
//        else if (choice == 2) niveaux = Moyen;
//        else niveaux = Difficile;
//
//        ParamMode(niveaux, lignes, colonnes, bombes); // Définit la grille et le nombre de bombes
//
//        // Allocation dynamique des grilles
//        int** board = new int* [lignes];
// 
//        int** visible = new int* [lignes];
// 
//        for (int i = 0; i < lignes; i++) {
//            board[i] = new int[colonnes];
// 
// 
//            visible[i] = new int[colonnes];
//        }
//
//        // Initialisation des grilles
//        for (int i = 0; i < lignes; i++) {
//            for (int j = 0; j < colonnes; j++) {
//                board[i][j] = 0;   // Pas de bombe
//                visible[i][j] = 0; // Case cachée
//            }
//        }
//
//        PlaceBombs(board, lignes, colonnes, bombes); // Placement des bombes
//
//        bool perdu = false, victoire = false;
//        int menu = -1;
//
//        // Boucle principale du jeu
//        while (!perdu && !victoire && menu != 0) {
// 
//            cout << endl << "=== MENU ===" << endl;
//            cout << "1. Afficher la grille" << endl;
// 
//            cout << "2. Choisir une cellule" << endl;
// 
//            cout << "3. Mettre/retirer un drapeau" << endl;
//            cout << "0. Quitter" << endl;
//            cout << "Votre choix : ";
//            cin >> menu;
//
//            int i, j;
//            switch (menu) {
// 
//            case 1: print(board, visible, lignes, colonnes, perdu); break;
// 
//            case 2:
// 
//                cout << "Coordonnees (ligne colonne) : ";
//                cin >> i >> j;
// 
//                if (i > 0 && i <= lignes && j > 0 && j <= colonnes) {
//                    perdu = Select(i - 1, j - 1, board, visible, lignes, colonnes);
// 
//                    victoire = CheckVictory(board, visible, lignes, colonnes);
//                }
//                else cout << "Coordonnees hors de la grille !" << endl;
//                break;
//            case 3:
// 
//                cout << "Coordonnees (ligne colonne) : ";
// 
//                cin >> i >> j;
//                if (i > 0 && i <= lignes && j > 0 && j <= colonnes) Flag(i - 1, j - 1, visible);
//                else cout << "Coordonnees hors de la grille !" << endl;
// 
//                break;
// 
//            case 0: cout << "Fin du jeu." << endl; break;
//            default: cout << "Choix invalide." << endl; break;
// 
//            }
//
//            if (!perdu && victoire) {
// 
//                cout << "BRAVO ! Vous avez gagné !" << endl;
//                print(board, visible, lignes, colonnes, false);
//            }
//        }
//
//        if (perdu) print(board, visible, lignes, colonnes, true); // Affiche bombes si perdu
//
//        // Libération mémoire
//        for (int i = 0; i < lignes; i++) { delete[] board[i]; delete[] visible[i]; }
// 
//        delete[] board; delete[] visible;
//
//        int rep;
//        if (perdu || victoire) {
//            cout << "Voulez-vous rejouer ? (1=Oui, 0=Non) : ";
// 
//            cin >> rep;
//            rejouer = (rep == 1);
//        }
//        else rejouer = false;
//    }
//
//    return 0;
//}