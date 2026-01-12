# IN104

Ce projet a été réalisé dans le cadre du cours d'informatique IN104 de l'ENSTA Paris. Le projet a été réalisé par deux élèves : Jeremy Borrega et Alexandre Tyl. 
Le but de ce projet était d'implémenter dans le langage C le jeu de société du bobail. Le bobail est un jeu de société africain qui se joue à deux avec des pions et dont le but est de remporter en capturant un pion neutre appelé bobail ou d'empêcher ce dernier de bouger.

Ce projet a été réalisé en deux parties. La première partie était dédiée à implémenter le jeu pour que deux jours puissent jouer l'un contre l'autre sur un même terminal et la seconde partie a été dédiée à réaliser une IA afin qu'un joueur puisse jouer seul.

Pour jouer au bobail à l'aide de notre projet, il faut installer notre projet et le compiler dans une interface qui permette de la faire (gcc). L'interface graphique est directement disponible sur le terminal (toutes les actions se réalisent directement dans le terminal). Quant à l'IA, elle a été réalisée à l'aide de la fonction rand() disponible dans la bibliothèque <stdlib.h> et choisit aléatoire un coup à jouer (le code s'assure que le coup choisi est valable).

Pour jouer : télécharger le dossier, placer vous depuis le terminal dans le dossier du projet, ensuite inscrivez les commandes suivantes : make ; ./bobai.x
