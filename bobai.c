#include "technique.c"
#include "plateau.c"
#include "afficher.c"
#include "utilitaireJeu.c"

void déplacerBobai(struct bobai* jeu, int playerNum, int typePion, int numéroPion){
	int casePion = recherche_case(jeu, numéroPion, typePion);
	int i = (casePion - 1) / 5;
	int j = (casePion - 1) % 5;

	int* coups = coups_possibles(jeu, i, j);

	int caseChoisie = -1;            

    if(jeu->IAJoue && playerNum == jeu->numéroIA){ //IA qui joue
    	int indice_coup_possible = rand()%(jeu->nombre_coups_possible_ia);
    	caseChoisie = coups[indice_coup_possible];
    	printf("La case choisie est %d \n",caseChoisie);
    }
 	else{ //Joeur qui joue
 		while (!estDansTableau(caseChoisie, coups, 8))
 			scanf("%d", &caseChoisie);
 	}

 	deplacer(jeu, casePion, caseChoisie, typePion);

 	free(coups);
}

void déplacerPion(struct bobai* jeu, int playerNum){
	/* Choix du pion à jouer */
	int c ;

    if(jeu->IAJoue && playerNum == jeu->numéroIA){ //IA qui joue
    	c = rand()%(5) + 1;
    	printf("Le pion choisi est %d \n",c);
    }
	else //Joueur qui joue
	scanf("%d", &c);

	int casePion = recherche_case(jeu, c, playerNum + 1);

	int i = (casePion - 1) / 5;
	int j = (casePion - 1) % 5;

	int* coups = coups_possibles(jeu, i, j);

	/* Choix de la case dans laquelle déplacer le pion choisi */
	int caseChoisie = -1;

    if(jeu->IAJoue && playerNum == jeu->numéroIA){ //IA qui joue
    	int indice_coup_possible = rand()%(jeu->nombre_coups_possible_ia);
    	caseChoisie = coups[indice_coup_possible];
    	printf("La case choisie est %d \n",caseChoisie);
    }
	else{ //joueur qui joue
		while (!estDansTableau(caseChoisie, coups, 8)){
			printf("Choisissez la case dans laquelle vous souhaitez déplacer le pion !\n");
			scanf("%d", &caseChoisie);
		}
	}

	deplacer(jeu, casePion, caseChoisie, playerNum + 1);

	free(coups);
}

int main(int argc, char const *argv[])
{
	struct bobai jeu;
	printf("Bonjour ! Combien de joueurs êtes vous ?\n");
	int nombreJoueurs = -1;
	while(nombreJoueurs < 0 || nombreJoueurs > 2)
		scanf("%d", &nombreJoueurs);


	if (nombreJoueurs == 1){
		printf("Quel est votre nom ?\n");
		char nomJoueur[50];
		scanf("%s", nomJoueur);

		printf("Voulez-vous être joueur 1 ou joueur 2 contre l'IA ?\n");
		int joueurCommencer = -1;
		while(joueurCommencer != 1 && joueurCommencer != 2)
			scanf("%d", &joueurCommencer);

		if (joueurCommencer == 1)
			initialiser(&jeu, nomJoueur, "IA", true, 1);
		else
			initialiser(&jeu, "IA", nomJoueur, true, 0);

	}
	else{
		printf("Quel est le nom du joueur 1 ?\n");
		char nomJoueur1[50];
		scanf("%s", nomJoueur1);

		printf("Quel est le nom du joueur 2 ?\n");
		char nomJoueur2[50];
		scanf("%s", nomJoueur2);
		
		initialiser(&jeu, nomJoueur1, nomJoueur2, false, -1);
	}

	int playerNum = 0;

	afficher_jeu(&jeu);
    
	while (seek_win(&jeu, playerNum + 1) == 0){
		char* playerChar;
		int colorPlayer;

		if (playerNum == 0){
			colorPlayer = 31;
			playerChar = jeu.joueur1; 
		}
		else{
			colorPlayer = 32;
			playerChar = jeu.joueur2; 
		}

		if (jeu.nombreDeTours != 1){ // deplacement du bobai
			printf("Nous sommes au tour n°%d : il est temps de jouer le bobai \033[0;%dm%s\033[0;37m !\n", jeu.nombreDeTours, colorPlayer, playerChar);
            déplacerBobai(&jeu, playerNum, -1, 1);
		}
		else		
			printf("Nous sommes au tour n°%d : il est temps de jouer un pion \033[0;%dm%s\033[0;37m !\n", jeu.nombreDeTours, colorPlayer, playerChar);

		if (jeu.nombreDeTours != 1 && seek_win(&jeu, playerNum + 1) == 0){//On regarde ici si le joueur a réussi à ramener le Bobai dans sa ligne. Le playerNum + 1 vient simplement du fait que les joueurs sont désignés par 1 ou 2.
			afficher_jeu(&jeu);
			printf("Déplacez maintenant un de vos pion !\n");
		}		
		else if (jeu.nombreDeTours != 1)
			break;

		déplacerPion(&jeu, playerNum);

		jeu.nombreDeTours++;
		playerNum = (jeu.nombreDeTours + 1) % 2;
		afficher_jeu(&jeu);
		printf("\n()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()\n\n");
	}

	afficher_vainqueur(&jeu, seek_win(&jeu, playerNum + 1));
	free(jeu.plateau);
	return 0;
}