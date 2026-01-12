/* Ci-après sont codées les fonctions utilitaires pour le cours du jeu. Par exemple, une fonction qui va détecter les 
coups possibles pour un pion, une fonction qui va déplacer un pion etc... */


/* Fonction qui va chercher si un joueur est gagnant (1 ou 2). Si personne n'est gagnant, cette fonction renvoie 0 et le 
jeu continue ! C'est cette fonction qui va diriger la boucle de jeu en étant appellée à chaque tour. */
int seek_win(struct bobai* jeu, int joueur){ /* renvoie int gagnant*/
	for(int i = 0;i<5;i++){
		if(jeu->plateau[0][i]==-1){ //le pion jaune est sur la premiere ligne
			return 2;
		}
	}

	for(int i = 0;i<5;i++){
		if(jeu->plateau[4][i]==-1){ //le pion jaune est sur la derniere ligne
			return 1;
		}
	}

	int k; //indice du point jaune
	int l;

	for(int i = 0;i<5;i++){ //trouver le bobai
		for(int j = 0;j<5;j++){
			if(jeu->plateau[i][j]==-1){
				k = i;
				l = j;
			}
		}
	}


	int** plateau = jeu->plateau;
	bool freedom = false;

	freedom |= (0 <= k-1 && k-1 < 5 && 0 <= l-1 && l-1 < 5 && plateau[k-1][l-1] == 0);
	freedom |= (0 <= k-1 && k-1 < 5 && 0 <= l && l < 5 && plateau[k-1][l] == 0);
	freedom |= (0 <= k-1 && k-1 < 5 && 0 <= l+1 && l+1 < 5 && plateau[k-1][l+1] == 0);
	freedom |= (0 <= k && k < 5 && 0 <= l-1 && -1 < 5 && plateau[k][l-1] == 0);
	freedom |= (0 <= k && k < 5 && 0 <= l+1 && l+1 < 5 && plateau[k][l+1] == 0);
	freedom |= (0 <= k+1 && k+1 < 5 && 0 <= l-1 && l-1 < 5 && plateau[k+1][l-1] == 0);
	freedom |= (0 <= k+1 && k+1 < 5 && 0 <= l && l < 5 && plateau[k+1][l] == 0);
	freedom |= (0 <= k+1 && k+1 < 5 && 0 <= l+1 && l+1 < 5 && plateau[k+1][l+1] == 0);

	if(!freedom){
		return -joueur;
	}
	
	return 0;
} 

/* Renvoie le tableau contenant les coups accessible du pion situé en indice (i,j), les cases accessibles sont représentées
par leur numéro de case 5*i + j+1 */
int* coups_possibles(struct bobai* jeu, int i, int j){
	int** plateau = jeu->plateau;
	int indicePion = 5*i + j+1;
	int typePion = plateau[i][j];

	int* coupsPossibles = malloc(sizeof(int)*25);
	int nombreCoupsPossibles = 0;

	void presetCoups(int k, int l, int directionK, int directionL, bool jaune){
		bool obstacle = false;
		int* coupsPlausibles = malloc(sizeof(int)*5);
		int nombreCoupsPlausibles = 0;

		while	(0 <= k && k < 5 && 0 <= l && l < 5 && !obstacle){
			//printf("%d (%d,%d) : %d\n", 5*k+l+1,k,l,plateau[k][l]);
			if (plateau[k][l] != 0)
				obstacle = true;
			else{
				coupsPlausibles[nombreCoupsPlausibles] = 5*k + l+1;
				nombreCoupsPlausibles++;
			}
			if (!jaune){
				k += directionK;
				l += directionL;
			}
			else
				break;			
		}

		if (nombreCoupsPlausibles > 0){
			coupsPossibles[nombreCoupsPossibles] = coupsPlausibles[nombreCoupsPlausibles-1];
			nombreCoupsPossibles++;
		}

		jeu->nombre_coups_possible_ia = nombreCoupsPossibles;

		free(coupsPlausibles);
	}

	bool estJaune = (typePion == -1);
	// Coups verticaux haut
	presetCoups(i-1, j, -1, 0, estJaune);

	// Coups verticaux bas
	presetCoups(i+1, j, 1, 0, estJaune);

	// Coups horizontaux gauche
	presetCoups(i, j-1, 0, -1, estJaune);

	// Coups horizontaux droite
	presetCoups(i, j+1, 0, 1, estJaune);

	// Coups diagonaux haut gauche
	presetCoups(i-1, j-1, -1, -1, estJaune);

	// Coups diagonaux haut droite
	presetCoups(i-1, j+1, -1, +1, estJaune);

	// Coups diagonaux bas gauche
	presetCoups(i+1, j-1, +1, -1, estJaune);

	// Coups diagonaux bas droite
	presetCoups(i+1, j+1, +1, +1, estJaune);

	afficher_jeu_pion(jeu, indicePion, coupsPossibles, nombreCoupsPossibles);

	return coupsPossibles;
}

/* Cette fonction va retourner le numéro de case (5*i + j+1) du pion choisi. Chaque joueur a 5pions, lorsque le joueur
choisi de joueur son pion n°k, il faut pouvoir connaître dans quelle case ce dernier se trouve. */
int recherche_case(struct bobai* jeu, int pion, int joueur){ //return -2 en cas d'erreur
	int index = 1;

	for (int i = 0;i<5;i++){
		for (int j = 0;j<5;j++){
			if ((jeu->plateau[i][j]==joueur) && (index==pion))
				return 5*i + j + 1 ;

			if (jeu->plateau[i][j] == joueur)
				index++;
		}
	}

	return -2;
}

//Fonction assez explicite de déplacement d'un pion.
void deplacer(struct bobai* jeu, int caseInitiale, int caseFinale, int joueur){
	jeu->plateau[(caseInitiale - 1) / 5][(caseInitiale - 1) % 5] = 0;
	jeu->plateau[(caseFinale - 1) / 5][(caseFinale - 1) % 5] = joueur;
}