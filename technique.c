#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include "integer_bistree.h"
#include "bitreealg.h"
#include "integer_list.h"

/* Ci-après sont codées les fonctions de type "technique" */

//Prends un tableau d'entiers de taille n en entrée et en affiche les éléments
void afficherTableau(int* tab, int n){
	printf("(");
	for (int i = 0; i < n-1; ++i)
		printf("%d, ", tab[i]);
	printf("%d)\n", tab[n-1]);
}

//Fonction qui renvoie true si l'entier x est dans le tableau d'entiers tab de taille n et false sinon
bool estDansTableau(int x, int* tab, int n){
	for (int i = 0; i < n; ++i){
		if (tab[i] == x)
			return true;
	}
	return false;
}