#define _CRT_SECURE_NO_WARNINGS 1
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

struct atome {
	char nom[3];
	int quantite;
};

struct molecule {
	struct atome* atomes;
	int nb_atomes;
	int capacite;
	int coeff_sto;
	bool est_react;
};

bool verif_equilibre(int nb_mol, struct molecule* lst_mol) {

	struct atome_verif_temp {
		char nom[3];
		int quantite_react;
		int quantite_prod;
	};

	struct atome_verif_temp agreg[256] = { 0 };
	int nb_agreg = 0;

	// Une seule boucle sur toutes les molécules
	for (int i = 0; i < nb_mol; i++) {
		for (int j = 0; j < lst_mol[i].nb_atomes; j++) {

			// Cherche si cet atome est déjà dans agreg
			int k = 0;
			bool trouve = false;
			while (k < nb_agreg) {
				if (strcmp(lst_mol[i].atomes[j].nom, agreg[k].nom) == 0) {
					trouve = true;
					break;
				}
				k++;
			}

			// Si pas encore vu, on l'ajoute
			if (!trouve) {
				strcpy(agreg[nb_agreg].nom, lst_mol[i].atomes[j].nom);
				agreg[nb_agreg].quantite_react = 0;
				agreg[nb_agreg].quantite_prod = 0;
				k = nb_agreg;
				nb_agreg++;
			}

			// On ajoute la quantité du bon côté selon est_react
			int contribution = lst_mol[i].atomes[j].quantite * lst_mol[i].coeff_sto;
			if (lst_mol[i].est_react) {
				agreg[k].quantite_react += contribution;
			}
			else {
				agreg[k].quantite_prod += contribution;
			}
		}
	}

	// Comparaison réactifs vs produits pour chaque atome
	bool equilibre = true;
	for (int i = 0; i < nb_agreg; i++) {
		if (agreg[i].quantite_react != agreg[i].quantite_prod) {
			printf("Atome %s : %d reactifs vs %d produits\n",
				agreg[i].nom, agreg[i].quantite_react, agreg[i].quantite_prod);
			equilibre = false;
		}
	}

	if (equilibre)
		printf("L'equation est equilibree !\n");

	return equilibre;
}

char (*compte_atome_different(int nb_mol, struct molecule* lst_mol, int* nb))[3] {

	int capacite = 10;
	char (*lst_atome)[3] = malloc(capacite * sizeof(*lst_atome));

	int nb_atomes_differents = 0;

	for (int i = 0; i < nb_mol; i++) {
		for (int j = 0; j < lst_mol[i].nb_atomes; j++) {

			int k = 0;
			bool trouve = false;

			while (k < nb_atomes_differents) {
				if (strcmp(lst_mol[i].atomes[j].nom, lst_atome[k]) == 0) {
					trouve = true;
					break;
				}
				k++;
			}

			if (!trouve) {
				if (nb_atomes_differents == capacite) {
					capacite *= 2;
					lst_atome = realloc(lst_atome, capacite * sizeof(*lst_atome));
				}

				strcpy(lst_atome[nb_atomes_differents], lst_mol[i].atomes[j].nom);
				nb_atomes_differents++;
			}
		}
	}

	*nb = nb_atomes_differents;
	return lst_atome;
}


int main() {

	// Liste unique de molécules, allouée dynamiquement
	int capacite_molecule = 6;
	struct molecule* liste_molecule = malloc(capacite_molecule * sizeof(struct molecule));
	int nb_molecule = 0;

	int capacite_atome = 10;
	struct atome* atomes_mol_courante = malloc(capacite_atome * sizeof(struct atome));

	char chaine[] = "CH4 + 2O2 = CO2 + 2H2O";

	int i = 0;
	int nb_atomes = 0;
	int len_chaine = strlen(chaine);
	int coeff_sto = 1;
	bool isreact = true;

	while (i < len_chaine) {
		int quantite = 1;
		char nom_atome[3] = { 0 };
		char caractere = chaine[i];

		if (caractere == '=') {

			// CORRECTION : on sauvegarde la molécule AVANT de basculer isreact
			if (nb_atomes > 0) {
				// Realloc si besoin
				if (nb_molecule == capacite_molecule) {
					capacite_molecule *= 2;
					liste_molecule = realloc(liste_molecule, capacite_molecule * sizeof(struct molecule));
				}
				liste_molecule[nb_molecule].atomes = malloc(nb_atomes * sizeof(struct atome));
				memcpy(liste_molecule[nb_molecule].atomes, atomes_mol_courante, nb_atomes * sizeof(struct atome));
				liste_molecule[nb_molecule].nb_atomes = nb_atomes;
				liste_molecule[nb_molecule].coeff_sto = coeff_sto;
				liste_molecule[nb_molecule].est_react = true; // encore réactif ici
				nb_molecule++;
			}

			isreact = false; // on bascule APRÈS la sauvegarde
			nb_atomes = 0;
			coeff_sto = 1;
		}
		else if (caractere == '+') {

			// Realloc si besoin
			if (nb_molecule == capacite_molecule) {
				capacite_molecule *= 2;
				liste_molecule = realloc(liste_molecule, capacite_molecule * sizeof(struct molecule));
			}
			liste_molecule[nb_molecule].atomes = malloc(nb_atomes * sizeof(struct atome));
			liste_molecule[nb_molecule].nb_atomes = nb_atomes;
			liste_molecule[nb_molecule].coeff_sto = coeff_sto;
			memcpy(liste_molecule[nb_molecule].atomes, atomes_mol_courante, sizeof(struct atome) * nb_atomes);
			liste_molecule[nb_molecule].est_react = isreact;
			nb_molecule++;

			coeff_sto = 1;
			nb_atomes = 0;
		}
		else if (isdigit(caractere)) {
			coeff_sto = 0;
			while (chaine[i] != '\0' && isdigit(chaine[i])) {
				coeff_sto *= 10;
				coeff_sto += chaine[i] - '0';
				i++;
			}
			continue;
		}
		else if (isupper(caractere)) {

			nom_atome[0] = caractere;
			nom_atome[1] = '\0';
			nom_atome[2] = '\0';

			i++;
			if (islower(chaine[i])) {
				nom_atome[1] = chaine[i];
				nom_atome[2] = '\0';
				i++;
			}

			quantite = 1;
			if (isdigit(chaine[i])) {
				quantite = 0;
				while (isdigit(chaine[i])) {
					quantite = quantite * 10 + (chaine[i] - '0');
					i++;
				}
			}

			// Realloc atomes si besoin
			if (nb_atomes == capacite_atome) {
				capacite_atome *= 2;
				atomes_mol_courante = realloc(atomes_mol_courante, capacite_atome * sizeof(struct atome));
			}

			strcpy(atomes_mol_courante[nb_atomes].nom, nom_atome);
			atomes_mol_courante[nb_atomes].quantite = quantite;
			nb_atomes++;

			continue;
		}

		i++;
	}

	// Sauvegarde de la dernière molécule
	if (nb_atomes > 0) {
		if (nb_molecule == capacite_molecule) {
			capacite_molecule *= 2;
			liste_molecule = realloc(liste_molecule, capacite_molecule * sizeof(struct molecule));
		}
		liste_molecule[nb_molecule].atomes = malloc(nb_atomes * sizeof(struct atome));
		memcpy(liste_molecule[nb_molecule].atomes, atomes_mol_courante, nb_atomes * sizeof(struct atome));
		liste_molecule[nb_molecule].nb_atomes = nb_atomes;
		liste_molecule[nb_molecule].coeff_sto = coeff_sto;
		liste_molecule[nb_molecule].est_react = isreact;
		nb_molecule++;
	}

	// Affichage debug
	for (int i = 0; i < nb_molecule; i++) {
		printf("[%s] Molecule %d  coeff_sto=%d :\n",
			liste_molecule[i].est_react ? "REACT" : "PROD",
			i, liste_molecule[i].coeff_sto);
		for (int j = 0; j < liste_molecule[i].nb_atomes; j++) {
			printf("  Atome %s x%d\n",
				liste_molecule[i].atomes[j].nom,
				liste_molecule[i].atomes[j].quantite);
		}
	}

	printf("\n");

	verif_equilibre(nb_molecule, liste_molecule);

	int nb_atome_different;
	char (*liste_atome_different)[3] = compte_atome_different(nb_molecule, liste_molecule, &nb_atome_different);
	for (int i = 0;i < nb_atome_different;i++) {
		printf("%d : %s\n", i,liste_atome_different[i]);
	}

	//nb de ligne, nb de colonne
	int matrice[nb_atome_different][nb_molecule];

	// Libération mémoire
	for (int i = 0; i < nb_molecule; i++) {
		free(liste_molecule[i].atomes);
	}
	free(liste_molecule);
	free(atomes_mol_courante);
	free(liste_atome_different);
	return 0;
}