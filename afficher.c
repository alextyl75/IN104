/* Ci-après sont codées les fontions qui vont afficher le plateau du Bobai dans la console. Il y a également d'autres
fonctions d'affichages annexes qui permettent d'afficher le vaincqueur par exemple. */


//Cette fonction affiche le jeu dans l'état actuel. En couleur etc.
void afficher_jeu(struct bobai* jeu){

	int rouge = 1;
	int vert = 1;

	void ligne(){
		for(int j = 0 ;j<26;++j)
			printf("-");
		printf("\n");
	}

	ligne();

	for (int i = 0; i < 5; ++i)
	{
		printf("| ");
		for (int j = 0; j < 5; ++j){
			int pion = jeu->plateau[i][j];

			if(pion == 1){
				printf("\033[1;31mR%d\033[0;37m | ",rouge);
				rouge++;
			}

			if(pion == 2){
				printf("\033[0;32mV%d\033[0;37m | ",vert);
				vert++;
			}

			if(pion == -1)
				printf("\033[0;33mJ0\033[0;37m | ");

			if(pion == 0)
				printf("   | ");
		}

		printf("\n");

		ligne();
	}
}


/* Cette fonction va afficher le plateau en indiquant également les cases qui sont possible d'accès par le pion choisi par
le joueur. Ces cases accessibles sont coloriées en bleu ciel et présente un numéro correspondant à 5*i + j+1 avec (i,j)
les coordonnées de la dite case dans le plateau/matrice. */
void afficher_jeu_pion(struct bobai* jeu, int indicePion, int* coupsPossibles, int nombreCoupsPossibles){

	int rouge = 1;
	int vert = 1;

	void ligne(){
		for(int j = 0 ;j<26;++j)
			printf("-");
		printf("\n");
	}

	ligne();
	for (int i = 0; i < 5; ++i)
	{
		printf("| ");
		for (int j = 0; j < 5; ++j){

			int pion = jeu->plateau[i][j];
			int indiceCase = i*5 + j+1;

			if(pion == 1){
				if (indiceCase == indicePion)
					printf("\033[0;94mR%d\033[0;37m",rouge);				
				else
					printf("\033[1;31mR%d\033[0;37m",rouge);
				printf(" | ");
				rouge++;
			}

			if(pion == 2){
				if (indiceCase == indicePion)
					printf("\033[0;94mV%d\033[0;37m",vert);
				else
					printf("\033[0;32mV%d\033[0;37m",vert);
				printf(" | ");
				vert++;
			}

			if(pion == -1){
				if (indiceCase == indicePion)
					printf("\033[0;94mJ0\033[0;37m");
				else
					printf("\033[0;33mJ0\033[0;37m");
				printf(" | ");
			}

			if(pion == 0){
				if (nombreCoupsPossibles > 0 && estDansTableau(indiceCase, coupsPossibles, nombreCoupsPossibles)){
					if (indiceCase < 10)
						printf("\033[0;36m0%d\033[0;37m | ", indiceCase);
					else
						printf("\033[0;36m%d\033[0;37m | ", indiceCase);
				}
				else
					printf("   | ");
			}
		}

		printf("\n");

		ligne();
	}
}


//Fonction qui affiche le vainqueur.
void afficher_vainqueur(struct bobai* jeu, int resultat){
	if(resultat == 2)
		printf("%s a gagné la partie en ramenant le bobai au bercail ! \n",jeu->joueur2);
	if(resultat == 1)
		printf("%s a gagné la partie en ramenant le bobai au bercail ! \n",jeu->joueur1);
	if(resultat == -1)
		printf("Le Bobai est bloqué ! Cela veut dire que %s a gagné :(\n", jeu->joueur2);
	if(resultat == -2)
		printf("Le Bobai est bloqué ! Cela veut dire que %s a gagné :(\n", jeu->joueur1);
	if(resultat == 0)
		printf("Pas de vainqueur, la partie continue ! \n");

	afficher_jeu(jeu);
}