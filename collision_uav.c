#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <time.h>

/* Structure Drone */

typedef struct
{
    int id;
    float x;
    float y;
    float z;

} Drone;

/* 
   Structure pour stocker le résultat*/

typedef struct
{
    Drone *d1;
    Drone *d2;
    float distance;

} Resultat;

/* 
   Fonction de calcul de distance euclidienne 3D */

float calculDistance(Drone *a, Drone *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return sqrt(dx * dx + dy * dy + dz * dz);
}

/*
   Fonction d'échange de deux drones
 */

void echanger(Drone *a, Drone *b)
{
    Drone temp = *a;
    *a = *b;
    *b = temp;
}

/* 
   Partition QuickSort selon x
*/

int partition(Drone *debut, int bas, int haut)
{
    float pivot = (debut + haut)->x;

    int i = bas - 1;
    int j;

    for (j = bas; j < haut; j++)
    {
        if ((debut + j)->x < pivot)
        {
            i++;

            echanger((debut + i), (debut + j));
        }
    }

    echanger((debut + i + 1), (debut + haut));

    return i + 1;
}

/* 
   QuickSort
 */

void quickSort(Drone *debut, int bas, int haut)
{
    if (bas < haut)
    {
        int pi = partition(debut, bas, haut);

        quickSort(debut, bas, pi - 1);
        quickSort(debut, pi + 1, haut);
    }
}

/* 
   Recherche des deux drones les plus proches
 */

Resultat plusProches(Drone *essaim, int n)
{
    Resultat res;

    res.distance = FLT_MAX;
    res.d1 = NULL;
    res.d2 = NULL;

    Drone *p1;
    Drone *p2;

    for (p1 = essaim; p1 < essaim + n; p1++)
    {
        /*
           Grâce au tri selon x,
           on compare uniquement les voisins proches.
        */

        for (p2 = p1 + 1;
             p2 < essaim + n &&
             ((p2->x - p1->x) < res.distance);
             p2++)
        {
            float d = calculDistance(p1, p2);

            if (d < res.distance)
            {
                res.distance = d;
                res.d1 = p1;
                res.d2 = p2;
            }
        }
    }

    return res;
}

/* 
   Fonction principale
 */

int main()
{
    int n = 10000;

    /* Allocation dynamique */
    Drone *essaim = (Drone *)malloc(n * sizeof(Drone));

    if (essaim == NULL)
    {
        printf("Erreur allocation memoire.\n");
        return 1;
    }

    srand(time(NULL));

    Drone *p;

    
    for (p = essaim; p < essaim + n; p++)
    {
        p->id = p - essaim;

        p->x = (float)(rand() % 1000);
        p->y = (float)(rand() % 1000);
        p->z = (float)(rand() % 1000);
    }

    
    quickSort(essaim, 0, n - 1);

    Resultat r = plusProches(essaim, n);

    /* Affichage */
    printf("=== RESULTAT ===\n\n");

    printf("Drone 1 : ID = %d\n", r.d1->id);
    printf("Position : (%.2f , %.2f , %.2f)\n\n",
           r.d1->x,
           r.d1->y,
           r.d1->z);

    printf("Drone 2 : ID = %d\n", r.d2->id);
    printf("Position : (%.2f , %.2f , %.2f)\n\n",
           r.d2->x,
           r.d2->y,
           r.d2->z);

    printf("Distance minimale = %.4f\n", r.distance);

    free(essaim);

    return 0;
}
