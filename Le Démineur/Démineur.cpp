#include <iostream>
#include <cstdlib>
#include <ctime>


using namespace std;


// Etape 1 : Choix du Mode

enum Mode { Facile, Moyen, Difficile };

// Fonction qui définit lignes, colonnes et bombes selon le mode choisi

void ParamMode(Mode lvl, int& lignes, int& colonnes, int& bombes) {

    switch (lvl) {

    case Facile:
        lignes = 9; colonnes = 9; bombes = 12;      // 15 % de 9x9 = 12
        break;


    case Moyen:
        lignes = 16; colonnes = 16; bombes = 38;    // 15 % de 16x16 = 38
        break;


    case Difficile:
        lignes = 30; colonnes = 16; bombes = 72;    // 15 % de 30x16 = 72
        break;
    }
}


// Si aucune bombe autour, on révèle toutes les cases voisines

int julianBombesdetect(int** board, int i, int j, int lignes, int colonnes) { // signifie que cette fonction renverra un entier (le nombre de bombes autour de la case (i, j)

    int count = 0; // Compteur de bombes autour

    for (int x = i - 1; x <= i + 1; x++)  // Parcourt les lignes voisines

        for (int y = j - 1; y <= j + 1; y++)  // Parcourt les colonnes voisines

            if (x >= 0 && x < lignes && y >= 0 && y < colonnes)

                if (board[x][y] == -1) count++;// Si bombe, incrémente le compteur

    return count;
}



void RevealZoneVide(int** board, int** visible, int i, int j, int lignes, int colonnes) {

    if (i < 0 || i >= lignes || j < 0 || j >= colonnes) return; // Hors limites, on arrête

    if (visible[i][j] == 1 || visible[i][j] == 2) return;   // Déjà révélée ou drapeau, on arrête

    visible[i][j] = 1; // Marque la case comme révélée

    if (julianBombesdetect(board, i, j, lignes, colonnes) == 0) {

        for (int x = i - 1; x <= i + 1; x++) { // Parcours les lignes

            for (int y = j - 1; y <= j + 1; y++) { //Parcours les colonnes

                if (!(x == i && y == j))

                    RevealZoneVide(board, visible, x, y, lignes, colonnes); // Vérifie que la case voisine (x, y) n'est pas la case actuelle (i, j)  

                // Si ce n'est pas la case de départ, on appelle récursivement RevealZoneVide  
               // Cela permet de révéler toutes les cases adjacentes vides automatiquement  

            }
        }
    }
}


void print(int** board, int** visible, int lignes, int colonnes, bool perdu = false) {

    cout << "   "; // Décalage pour les numéros de colonnes

    for (int j = 0; j < colonnes; j++) {

        if (j + 1 < 10) cout << "  " << j + 1 << " "; // Colonnes 1 à 9
        else cout << " " << j + 1 << " ";       // Colonnes >= 10
    }


    cout << endl;

    for (int i = 0; i < lignes; i++) { //Pour les numéros de lignes

        if (i + 1 < 10) cout << " " << i + 1 << " "; // Lignes 1 à 9

        else cout << i + 1 << " ";              // Lignes >=10

        for (int j = 0; j < colonnes; j++) {

            if (visible[i][j] == 2) cout << "[F]";           // Drapeau
            else if (visible[i][j] == 1) {                    // Case révélée
            if (board[i][j] == -1) cout << "[*]";        // Bombe

                else {

                    int n = julianBombesdetect(board, i, j, lignes, colonnes); // Nombre de bombes autour
                    
                    if (n == 0) cout << "   ";                // Case vide
                    else cout << " " << n << " ";         // Affiche le chiffre
                }
            }


            else {

                if (perdu && board[i][j] == -1) cout << "[*]"; // Affiche les bombes si perdu
                else cout << "[ ]";                         // Case cachée
            }
            cout << " "; // Espace entre cases
        }
        cout << endl;
    }
    cout << endl;
}



void PlaceBombs(int** bombsBoard, int lignes, int colonnes, int bombes) {

    srand(time(0)); // initialise la graine du hasard

    int placed = 0;
    while (placed < bombes) {
        int i = rand() % lignes; // Ligne aléatoire
        int j = rand() % colonnes; // Colonne aléatoire

        if (bombsBoard[i][j] != -1) { // -1 = bombe

            bombsBoard[i][j] = -1;
            placed++;  //chaque fois qu’une bombe est placée sur la grille, on augmente placed de 1. placed < bombes continue tant que le nombre de bombes placées est inférieur au nombre total de bombes à placer.
            
        }
    }
}

//VICTOIRE
bool Victory(int** board, int** visible, int lignes, int colonnes) {

    for (int i = 0; i < lignes; i++) {

        for (int j = 0; j < colonnes; j++) {

            if (board[i][j] != -1 && visible[i][j] != 1) return false; // Il reste des cases sûres
        }
    }
    return true; // Toutes les cases sûres révélées
}


bool Select(int i, int j, int** board, int** visible, int lignes, int colonnes) {

    if (visible[i][j] == 2) {  // Case marquée par un drapeau

        cout << "Il y a un drapeau sur cette case. Retirez-le pour la sélectionner." << endl;

        return false;            // On ne fait rien
    }

    if (board[i][j] == -1) {

        cout << "BOOM !!! " << endl;
        return true; // Partie perdue
    }

    RevealZoneVide(board, visible, i, j, lignes, colonnes); // la cellule est révélée
    return false; //Indique que le joueur n'a pas touché de bombe avec cette action donc la partie continue et le jeu n'est pas terminé

}

 


    void Flag(int i, int j, int** visible) {

        if (visible[i][j] == 2)
            visible[i][j] = 0; // Si elle est déjà marquée, on enlève le drapeau

        else if (visible[i][j] == 0)
            visible[i][j] = 2; // Sinon on met un drapeau
    }

 



    int main() {

        bool rejouer = true; // Permet de relancer le jeu

        while (rejouer) {

            bool perdu = false;
            bool victoire = false;

            int choice;
            int lignes = 0, colonnes = 0, bombes = 0;

            Mode niveaux;

            cout << " " << endl;
            cout << "=== CHOISISSEZ LA DIFFICULTE ===" << endl;
            cout << " " << endl;
            cout << "[1] Facile" << endl;
            cout << "[2] Moyen" << endl;
            cout << "[3] Difficile" << endl;
            cout << " " << endl;

            cout << "Votre choix :  ";

            cin >> choice;

            // Vérification de la saisi des chiffres :

            while (choice != 1 && choice != 2 && choice != 3) {
                cout << " Ce chiffre n'est pas valide. Veuillez taper 1, 2 ou 3 : ";
                cin >> choice;
            }

            // Attribution du mode :

            if (choice == 1) {
                niveaux = Facile;

                cout << " " << endl;
                cout << "Mode Facile choisi." << endl;
                cout << " " << endl;
            }
            else if (choice == 2) {
                niveaux = Moyen;

                cout << " " << endl;
                cout << "Mode Moyen choisi." << endl;
                cout << " " << endl;
            }
            else {

                cout << " " << endl;
                niveaux = Difficile;

                cout << "Mode Difficile choisi. Bon courage..." << endl;
                cout << " " << endl;
            }

            // Application des paramètres en fonction du mode séléctionné :

            ParamMode(niveaux, lignes, colonnes, bombes);

            cout << "Grille : " << lignes << " lignes " << colonnes << " colonnes avec " << bombes << " bombes." << endl;
            cout << " " << endl;

            // tableau :

            int** board = new int* [lignes];
            int** visible = new int* [lignes];

            for (int i = 0; i < lignes; i++) {
                board[i] = new int[colonnes]; 
                visible[i] = new int[colonnes];
            }

            // Création du tableau vide :

            for (int i = 0; i < lignes; i++) {
                for (int j = 0; j < colonnes; j++) {
                    board[i][j] = 0;
                    visible[i][j] = 0; // Case cachée
                }
            }

            // Placement des bombes

            PlaceBombs(board, lignes, colonnes, bombes);


            //  MENU PRINCIPAL 


            int menu = -1;

            while (!perdu && !victoire && menu != 0) {

                cout << "_______________________________________" << endl;
                cout << "                                       |" << endl;
                cout << " === MENU ===                          |" << endl;
                cout << "                                       |" << endl;
                cout << "1. Afficher la grille.                 |" << endl;
                cout << "2. Choisir une cellule.                |" << endl;
                cout << "3. Marquer une cellule avec un drapeau.| " << endl;
                cout << "                                       |" << endl;
                cout << "0. Quitter                             |" << endl;
                cout << "                                       |" << endl;
                cout << "_______________________________________|" << endl;
                cout << " " << endl;

                cout << "Votre choix : ";

                cin >> menu;


                // Vérification de saisie invalide
                if (menu < 0 || menu > 3) {
                    cout << " Choix invalide ! Veuillez taper 0, 1, 2 ou 3.";
                    continue; // on ne fait rien d'autre et on retourne au début de la boucle while(menu != 0)
                }



                int i, j;

                switch (menu) {

                case 1:

                    print(board, visible, lignes, colonnes, perdu);
                    break;

                case 2:

                    cout << "Choisissez les coordonnees de la ligne puis la colonne : ";
                    cin >> i >> j;


                    if (i > 0 && i <= lignes && j >= 0 && j <= colonnes) { //Vérification que les coordonnées choisies par le joueur sont valides



                        perdu = Select(i - 1, j - 1, board, visible, lignes, colonnes);// révèle la cellules choisi par le joueur, si on touche une bombe ça deviens true et le joueur perd

                        victoire = Victory(board, visible, lignes, colonnes); //vérifie si toutes les case sûres ont étérévélées

                    }

                    else
                        cout << "Coordonnees hors de la grille." << endl;

                    break;


                case 3:

                    cout << "Choisissez les coordonnees de la lignes puis la colonne : ";

                    cin >> i >> j;

                    if (i > 0 && i <= lignes && j > 0 && j <= colonnes) {

                        Flag(i - 1, j - 1, visible);
                    }

                    else
                        cout << "Coordonnees hors de la grille." << endl;
                    break;


                case 0:


                    cout << "Partie terminer." << endl;

                    menu = 0;
                    break;
                }
            }

            if (perdu) {

                print(board, visible, lignes, colonnes, true);
                cout << " " << endl;
                cout << " Defaite. " << endl;
            }

            else if (victoire) {

                print(board, visible, lignes, colonnes, false);

                cout << " " << endl;
                cout << "Victoire !" << endl;

            }

            // Libération mémoire

            for (int i = 0; i < lignes; i++) {

                
            }
            int fin;

            cout << " " << endl;
                cout << "Voulez-vous rejouer ? (1=Oui, 0=Non) : ";

                cin >> fin;

                rejouer = (fin == 1);

                cout << " " << endl;
            cout << "Merci d'avoir joué !";
            
        }
        return 0;
    }
