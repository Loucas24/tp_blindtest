#ifndef BLINDTEST
#define BLINDTEST

typedef struct 
{
    char nom[50];
    int score;
}Joueur;

typedef struct 
{
    char fichier[50];
    char nom[50];
    char artiste[50];
}Song;

typedef struct 
{
    char nom[50];
    int meilleur;
    struct ListeJoueurs * suivant;
}ListeJoueurs;

int load_songs(char *filename, Song * chanson);
int melange_chanson(Song * chanson, int count);
int gestion_joueur(Joueur * player);




#endif