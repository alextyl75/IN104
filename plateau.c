/* Ci-après sont codées les fonctions d'initialisation du Bobai. Le Bobai est constitué d'un plateau de jeu (grosso modo 
une matrice 5*5), de deux joueurs et d'un nombre de tours pour garder le cap. */

//Strucure c du bobai
struct bobai
{
    int** plateau;
    char* joueur1;
    char* joueur2;
    int nombreDeTours;
    bool IAJoue;
    int nombre_coups_possible_ia;
    int numéroIA;
};

/* Initialiser va allouer la mémoire pour le bobai. Cette fonction va également initialiser le plateau, avec les pions verts
situés en haut du plateau, les rouges en bas et le pion jaune au centre.
Dans ce projet, les pions sont représentés par des entiers :
  -> 1  : pion vert
  -> 2  : pion rouge
  -> -1 : pion jaune
  -> 0  : pas de pion 
*/
void initialiser(struct bobai* jeu, char* joueur1, char* joueur2, bool IAJoue, int numéroIA){
	int** grille = malloc(sizeof(int*)*5);
	for (int i = 0; i < 5; ++i)
		grille[i] = malloc(sizeof(int)*5);

	for (int i = 0; i < 5; ++i)
	{
		grille[4][i] = 1;
		grille[0][i] = 2;
	}
	grille[2][2] = -1;
	
	jeu->plateau = grille;
	jeu->joueur1 = joueur1;
	jeu->joueur2 = joueur2;
	jeu->nombreDeTours = 1;
	jeu->IAJoue = IAJoue;
	jeu->numéroIA = numéroIA;
}

//Remplir une grille vierge (pas de pions)
int* creer_grille() {
   int* grille = malloc(sizeof(int)*9);
   for (int i=0; i<9; ++i)
      grille[i] = 0;
   return grille;
}