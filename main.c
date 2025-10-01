#include <stdio.h>
#include <stdlib.h>

#include "contact.h"

//Menu Ajouter
void menuAjout(Liste* liste) {
    int choixA;
    do {
        printf("1. Ajouter au debut \n");
        printf("2. Ajout a la fin\n");
        printf("3. Ajouter apres un contact Specifique\n");
        printf("4. Retour\n");
        printf("\t\tChoix...");
        scanf("%d", &choixA);
        int NumeroTel;
        switch (choixA) {
            case 1:
                ajouterDebut(liste);
                break;
            case 2:
                ajouterFin(liste);
                break;
            case 3:
                printf("Saisissez le Numero de telephone derriere le quel on va ajouter le nouveau contact : ");
                scanf("%d",&NumeroTel);
                ajouterApres(liste , NumeroTel);
                break;
            case 4:
                printf("");
                break;
            default:
                printf("Choix invalide\n");
                break;
        }
    } while(choixA != 4);
}

//Menu Supprimer
void menuSupprime(Liste* liste) {
    int choixA;
    do {
        printf("1. Supprimer au debut \n");
        printf("2. Supprimer a la fin\n");
        printf("3. Supprimer apres un contact Specifique\n");
        printf("4. Retour\n");
        printf("\t\tChoix...");
        scanf("%d", &choixA);
        int NumeroTel;
        switch (choixA) {
            case 1:
                supprimerDebut(liste);
                break;
            case 2:
                supprimerFin(liste);
                break;
            case 3:
                printf("Saisissez le Numero de telephone derriere le quel on va supprime contact : ");
                scanf("%d",&NumeroTel);
                supprimerApres(liste , NumeroTel);
                break;
            case 4:
                printf("");
                break;
            default:
                printf("Choix invalide\n");
                break;
        }
    } while(choixA != 4);
}
int main()
{
    Liste liste = {NULL,NULL};
    int ChoixMenuP;
    do
    {
        printf("-- Menu principale --\n");
        printf("1-> Gestion des Contacts \n");
        printf("2-> Quitter \n");
        printf("\t\tChoix...");
        scanf("%d",&ChoixMenuP);
        switch(ChoixMenuP)
        {
            int ChoixMenuS , numRe , numMo , existe;
            Contact* contactRechercher=NULL;
        case 1:
            do
            {
                printf("\n--- Gestion des Contacts ---\n");
                printf("1. Ajouter un Contact\n");
                printf("2. Modifier un Contact\n");
                printf("3. Supprimer un Contact\n");
                printf("4. Rechercher un Contact\n");
                printf("5. Afficher les contacts\n");
                printf("6. Retour au menu principal\n");
                printf("\t\tChoix...");
                scanf("%d", &ChoixMenuS);
                switch(ChoixMenuS)
                    {
                    case 1:
                        menuAjout(&liste);
                        break;
                    case 2:
                        do
                        {
                            printf("Entrez le numero du contact a modifier (dois exister dans la liste): ");
                            scanf("%d",&numMo);
                            existe=numeroExiste(&liste , numMo);
                        }while(existe != 1);
                        contactRechercher = rechercher(&liste , numMo);
                        modifier(&liste , contactRechercher);
                        break;
                    case 3:
                        menuSupprime(&liste);
                        break;
                    case 4:
                        printf("Entrez le numero du contact que vous rechercher : ");
                        scanf("%d",&numRe);
                        contactRechercher=rechercher(&liste , numRe);
                        afficherUn(contactRechercher);
                        break;
                    case 5:
                        afficher(&liste);
                        break;
                    case 6:
                        break;
                    default:
                        printf("Option invalide\n");
                        break;
                    }
                }while(ChoixMenuS != 6);
                break;
        case 2:
            printf("Merci a la prochaine!!!!!!\n");
            break;

        default:
            printf("Option Invalide\n");
            break;
        }
    }while(ChoixMenuP != 2);

    return 0;
}
