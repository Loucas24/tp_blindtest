
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "header.h"


/* -------------------------------------------------- */
/* OUTILS SUR LES CHAINES                             */
/* -------------------------------------------------- */

/* Supprime les caractères de fin de ligne (\n ou \r) d'une chaîne */
void trim_newline(char *s) {
    size_t len = strlen(s);

    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

/* 
Normalise une chaîne :
- supprime les espaces inutiles
- convertit en minuscules
Permet de comparer deux réponses sans tenir compte
des majuscules et des espaces.
*/
void normalize_string(char *dest, const char *src) {
    int i = 0;
    int j = 0;
    int prev_space = 0;

    while (src[i] != '\0' && isspace((unsigned char)src[i])) {
        i++;
    }

    while (src[i] != '\0') {
        unsigned char c = (unsigned char)src[i];

        if (isspace(c)) {
            prev_space = 1;
        } else {
            if (prev_space && j > 0) {
                dest[j++] = ' ';
            }
            dest[j++] = (char)tolower(c);
            prev_space = 0;
        }

        i++;
    }

    dest[j] = '\0';
}

/* 
Compare deux chaînes après normalisation.
Retourne 1 si elles sont équivalentes, sinon 0.
*/
int string_equals_normalized(const char *a, const char *b) {
    char na[100];
    char nb[100];

    normalize_string(na, a);
    normalize_string(nb, b);

    return strcmp(na, nb) == 0;
}

/* -------------------------------------------------- */
/* GESTION AUDIO                                      */
/* -------------------------------------------------- */

/*
Lance la lecture d'un extrait audio avec ffplay.
start = instant de départ
seconds = durée de l'extrait
*/
void play_song_excerpt_at(const char *filename, int start, int seconds) {
    char command[1024];

    snprintf(command, sizeof(command),
             "ffplay -nodisp -autoexit -loglevel quiet -ss %d -t %d \"%s\"",
             start, seconds, filename);

    system(command);
}

/*
Charge les morceaux depuis songs.txt dans un tableau.
Retourne le nombre de morceaux chargés.
*/
int load_songs(char *filename, Song * chanson) {
    int taille = 100;
    if(chanson == NULL)
    {
        return 0;
    }
    FILE *f;
    char line[3 * 256];
    int count = 0;

    f = fopen(filename, "r");
    if (f == NULL) {
        perror("Erreur ouverture songs.txt");
        return -1;
    }

    while (fgets(line, sizeof(line), f) != NULL && count < 100) {
        char *file;
        char *title;
        char *artist;

        trim_newline(line);

        if (strlen(line) == 0) {
            continue;
        }

        file = strtok(line, ";");
        title = strtok(NULL, ";");
        artist = strtok(NULL, ";");

        if (file == NULL || title == NULL || artist == NULL) {
            printf("Ligne ignoree dans songs.txt.\n");
            continue;
        }

        if(count >= taille)
        {
            taille *= 2;
            chanson = realloc(chanson,sizeof(Song)*taille);
        }

        strcpy(chanson[count].fichier, file);
        strcpy(chanson[count].nom, title);
        strcpy(chanson[count].artiste, artist);



        count++;
    }

    fclose(f);
    return count;
}

int melange_chanson(Song * chanson, int count)
{
    if(chanson == NULL)
    {
        return 0;
    }

    for(int i = 0; i < count; i++)
    {
        int alea = rand() % count;

        char fichier_temp[50];
        strcpy(fichier_temp,chanson[i].fichier);
        char title_temp[50];
        strcpy(title_temp,chanson[i].nom);
        char artist_temp[50];
        strcpy(artist_temp,chanson[i].artiste);

        strcpy(chanson[i].fichier, chanson[alea].fichier);
        strcpy(chanson[i].nom, chanson[alea].nom);
        strcpy(chanson[i].artiste, chanson[alea].artiste);

        strcpy(chanson[alea].fichier,fichier_temp);
        strcpy(chanson[alea].nom, title_temp);
        strcpy(chanson[alea].artiste, artist_temp);

    }
}



int gestion_joueur(Joueur * player)
{
    int taille = 100;
    if(player == NULL)
    {
        return 0;
    }
    int count = 0;
    int nb_joueurs = 0;
    printf("Combien de joueurs ?\n");
    scanf("%d",&nb_joueurs);
    for(int i = 0; i < nb_joueurs; i++)
    {
        if (count>=taille)
        {
            taille *=2;
            player = realloc(player,sizeof(Joueur)*taille);
        }
        char nom[50];
        printf("Nom du joueur : ");
        scanf("%s",&nom);
        strcpy(player[i].nom,nom);
        player[i].score = 0;
        count += 1;
    }

    return count;
}


void load_player(Joueur * player, char filename[50], int nb_joueur)
{
    FILE * f;
    f = fopen(filename,"r+");
    for(int i = 0; i < nb_joueur; i++)
    {
        fprintf(f,"%s : %d\n", player[i].nom,player[i].score);
    }
    fclose(f);
}


/* -------------------------------------------------- */
/* PROGRAMME PRINCIPAL                                */
/* -------------------------------------------------- */

int main() {
    int count;
    int nb_joueur;
    srand(time(NULL));

    Joueur * player;
    player = malloc(sizeof(Joueur)*100);

    nb_joueur = gestion_joueur(player);
    Song * chanson = malloc(sizeof(Song)*100);
    count = load_songs("songs.txt",chanson);
    printf("Le blindtest va commencer en suivant l ordre d ajout des joueurs\n ");

    melange_chanson(chanson, count);
    for(int i = 0; i < nb_joueur; i++)
    {
        for(int j = 0; j < count; j++)
        {
            char answer_temp[50];
            play_song_excerpt_at(chanson[j].fichier, 15, 10);
            printf("Devinez nom ou auteur : ");
            getchar();
            fgets(answer_temp,50,stdin);
            trim_newline(answer_temp);
            if(string_equals_normalized(answer_temp,chanson[j].artiste) == 1 ||  string_equals_normalized(answer_temp,chanson[j].nom) == 1)
            {
                player[i].score += 1;
                printf("Bonne reponse pour %s\n",player[i].nom);
            }
            else{
                printf("Mauvaise reponse pour %s\n",player[i].nom);
            }
    }
    }
    
    for(int i = 0; i < nb_joueur; i++)
    {
        printf("%d bonne reponse pour %s\n",player[i].score,player[i].nom);
    }
    
    load_player(player,"players.txt",nb_joueur);




    return 0;
}