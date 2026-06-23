#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include"TRIPLES.h"
#include "structer_queue_expression.h"
#include "QUADRUPLE.h"
#include"Read_TEXT_FILE.c"
#include"modules_quadruple.c"
#include"modules_triples.c"
#include"indirect_triples.h"
#include"modules_indirect_triples.c"
#include"Display_indirect_triples.c"
#include"Display_quadruple.c"
#include"Display_triples.c"
int main() {
    Pointer_Q Q;
    Pointer_Li H=NULL;
    Pointer_ITR tabl2 [40];
    Pointer_TR* table=NULL;
    Pointer_TR H2=NULL;
    Pointer_ITR H3=NULL;
    int taille = 0;
    int choix=0;
    char nomFichier[10];
    bool choix1=0;
    printf("Entrez le nom du fichier exacte avec .txt : \n");
              fgets(nomFichier, sizeof(nomFichier), stdin);
              nomFichier[strcspn(nomFichier, "\n")] = 0;
                Q=lireFichierText(nomFichier);
                choix1=1;
            
    do {
        printf("\n====== MENU PRINCIPAL ======\n");
        printf("1. Afficher tableau des Quadruples\n");
        printf("2. Afficher tableau des Triples\n");
        printf("3. Afficher tableau des Triples Indirects\n");
        printf("4. Quitter\n");
        printf("Votre choix : \n");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
            if (choix1)
            {
             Q=lireFichierText(nomFichier);
             while (!Empty_Queue(Q))
             {
             creat_ligne(&H,Q);
             }
            afficherQuadruples(H);
            }
            
                break;
            case 2:
            if (choix1)
            {
             Q=lireFichierText(nomFichier);
             H2=creatllc_Op(Q,&table,&taille);
             printf("\n liste de chaine triples(!juste pour verification)");
             Display_list(H2);
             afficherTriples(H2);
            }
                break;
            case 3:
            if (choix1)
            {
            taille=0;
             Q=lireFichierText(nomFichier);
             H3=creatllc_OpI(Q,tabl2,&taille);
             printf("\n liste de chaine  inderct triples(!juste pour verification)");
             Display_listI(H3);
           afficherTableaupoiteur(tabl2,taille);
           afficher_inderect_Triples(H3,tabl2);
            }
                break;
            case 4:
                printf("Au revoir, MERCI\n");
                break;
            default:
                printf("Choix invalide. Réessayez.\n");
        }
    } while (choix != 4);

    return 0;
}