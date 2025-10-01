#include "contact.h"

//rechercher si un numero existe dans la liste ou non
int numeroExiste(Liste* liste , int numero)
{
    int exist;
    Contact* courant = liste->debut;
    while(courant!=NULL)
    {
        if(courant->numero == numero)
            return 1; // existe dans la liste
    courant = courant->suivant;
    }
    return 0; // n'existe pas dans la liste
}
//Creation d'un Contact
Contact* creation(Liste* liste)
{
    int exist;
    Contact* nouveauContact = (Contact*)malloc(sizeof(Contact));
    if(nouveauContact==NULL)
        {
            printf("[Erreur] : Erreur d'allocation memoire...\n");
            return NULL;
        }
    do
    {
        printf("Numero de telephone (qui n'existe pas dans la liste) : ");
        scanf("%d",&nouveauContact->numero);
        exist = numeroExiste(liste , nouveauContact->numero);
    }while(exist != 0);

    fflush(stdin);
    printf("Nom : ");
    gets(nouveauContact->nom);
    printf("E_mail : ");
    gets(nouveauContact->e_mail);
    do
    {
        printf("Groupe (famille , amis , travail): ");
        gets(nouveauContact->groupe);
    }while(strcmp(nouveauContact->groupe , "famille")!=0 && strcmp(nouveauContact->groupe , "amis")!=0 &&
           strcmp(nouveauContact->groupe , "travail") != 0 );
    nouveauContact->suivant=NULL;
    nouveauContact->precedent=NULL;
    return nouveauContact;
}
// Rechercher un contact
Contact* rechercher(Liste* liste, int numero)
{
    if(liste == NULL)
    {
        printf("[Erreur] : Liste vide\n");
        return NULL;
    }
    Contact* contact=liste->debut;
    while(contact!=NULL)
    {
        if(contact->numero == numero)
            return contact;
        else
            contact=contact->suivant;
    }
    printf("Le Numero insere n'existe pas dans la liste veuillez reessayer!!!\n");
    return NULL;
}
// Ajouter a la fin
void ajouterDebut(Liste* liste)
{
    Contact* nouveauContact = creation(liste);
    if(liste->debut == NULL)
    {
        liste->debut = nouveauContact;
        liste->fin = nouveauContact;
    }
    else
    {
        nouveauContact->suivant = liste->debut;
        liste->debut->precedent = nouveauContact;
        liste->debut = nouveauContact;
    }
}
// Ajouter a la fin
void ajouterFin(Liste* liste)
{
    Contact* nouveauContact = creation(liste);
    if(liste->debut == NULL)
    {
        liste->debut = nouveauContact;
        liste->fin = nouveauContact;
    }
    else
    {
        nouveauContact->precedent = liste->fin ;
        liste->fin->suivant = nouveauContact;
        liste->fin = nouveauContact;
    }
}
// Ajouter après un contact spécifique
void ajouterApres(Liste* liste , int numero)
{
    Contact* nouveauContact = creation(liste);
    if(liste->debut == NULL)
    {
        liste->debut = nouveauContact;
        liste->fin = nouveauContact;
    }
    else
    {
        Contact* courant = rechercher(liste , numero);
        // Cas ou le numero saisi n'existe dans la liste
        if(courant == NULL)
                return;
        // Cas ou le numero saisi existe en fin de liste
        if(courant->suivant == NULL)
        {
            nouveauContact->precedent=courant;
            courant->suivant = nouveauContact;
            liste->fin = nouveauContact;
        }
        // Cas general
        else
        {
            nouveauContact->precedent = courant;
            nouveauContact->suivant = courant->suivant;
            courant->suivant->precedent= nouveauContact;
            courant->suivant = nouveauContact;
        }
    }
}
// Supprimer au debut
void supprimerDebut(Liste* liste)
{
    //cas liste vide
    if (liste->debut == NULL)
    {
        printf("[Erreur] : Liste Vide\n");
        return;
    }
    Contact* courant = liste->debut;
    //Cas un seul element dans la liste
    if(liste->debut->suivant == NULL)
        liste->fin = NULL;
    //Cas courant
    else
    liste->debut->suivant->precedent = NULL;
    liste->debut = liste->debut->suivant;
    free(courant);
}
//Supprimer a la fin
void supprimerFin(Liste* liste)
{
    if (liste->debut == NULL)
    {
        printf("[Erreur] : Liste Vide\n");
        return;
    }
    Contact* courant = liste->fin;
    //Cas un seul element dans la liste
    if(liste->fin->precedent == NULL)
        liste->debut = NULL;
    // Cas courant
    else
    liste->fin->precedent->suivant = NULL;
    liste->fin = liste->fin->precedent;
    free(courant);
}
//Supprimer apres un contact specifique
void supprimerApres(Liste* liste , int numero)
{
    if (liste->debut == NULL)
    {
        printf("[Erreur] : Liste Vide\n");
        return;
    }
    Contact* courant = rechercher(liste , numero);
    if(courant==NULL)
        return;
    else
    {   //Cas ou l'element existe en fin de liste
        if(courant->suivant==NULL)
            {
                printf("[Erreur] : Aucun contact n'exite derriere le numero saisi\n");
                return;
            }
        if(courant->suivant->suivant == NULL)
        {
            supprimerFin(liste);
                return;
        }
        //Cas courant
        else
        {
            Contact* temp = courant->suivant;
            courant->suivant = temp->suivant;
            temp->suivant->precedent=courant;
            free(temp);
        }
    }
}
//modification
void modifier(Liste*liste , Contact* courant)
{
    int exist;
    if(courant == NULL)
        return;
    printf("**Entrez les nouvelles informations des contacts**\n");
    int nouveauNumero;
    do
    {
        printf("Nouveau Numero  : ");
        scanf("%d",&nouveauNumero);
        exist = (numeroExiste(liste , nouveauNumero)&&(courant->numero != nouveauNumero));
    }while(exist == 1);
    courant->numero = nouveauNumero;
    fflush(stdin);
    printf("Nom : ");
    gets(courant->nom);
    printf("E_Mail : ");
    gets(courant->e_mail);
    do
    {
        printf("Groupe(famille , amis , travail) : ");
        gets(courant->groupe);
    }while(strcmp(courant->groupe , "famille")!=0 && strcmp(courant->groupe , "amis")!=0 && strcmp(courant->groupe , "travail") != 0 );
}
// Afficher la liste
void afficher(Liste* liste) {
    if(liste->debut == NULL)
    {
        printf("[Erreur] : Liste Vide\n");
        return;
    }
    Contact* courant = liste->debut;
    printf("\t**Contacts**\n");
    printf("-----------------------------------------------------------------\n");
    while (courant != NULL) {
        printf("Numero: %d | Nom: %s | E_Mail: %s | Groupe: %s\n", courant->numero, courant->nom, courant->e_mail , courant->groupe);
        printf("-----------------------------------------------------------------\n");
        courant = courant->suivant;
    }
}
//Afficher un contact
void afficherUn(Contact* courant)
{
     if(courant == NULL)
    {
        printf("[Erreur] : Le contact n'existe pas\n");
        return;
    }
        printf("Numero: %d | Nom: %s | E_Mail: %s | Groupe: %s\n", courant->numero, courant->nom, courant->e_mail , courant->groupe);
        printf("-----------------------------------------------------------------\n");
}
