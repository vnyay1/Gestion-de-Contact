#ifndef CONTACT_H_INCLUDED
#define CONTACT_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Contact
{
    int numero;
    char nom[50];
    char e_mail[50];
    char groupe[50];
    struct Contact* suivant;
    struct Contact* precedent;
}Contact;
typedef struct Liste
{
    struct Contact* debut;
    struct Contact* fin ;
}Liste;

int numeroExiste(Liste* liste , int numero);
Contact* creation(Liste* liste);
Contact* rechercher(Liste* liste, int numero);
void ajouterDebut(Liste* liste);
void ajouterFin(Liste* liste);
void ajouterApres(Liste* liste , int numero);
void supprimerDebut(Liste* liste);
void supprimerFin(Liste* liste);
void supprimerApres(Liste* liste , int numero);
void modifier(Liste* liste , Contact* contactModifier);
void afficher(Liste* liste);
void afficherUn(Contact* courant);



#endif // CONTACT_H_INCLUDED
