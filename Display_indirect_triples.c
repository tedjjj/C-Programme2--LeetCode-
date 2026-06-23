
void afficherTableaupoiteur(Pointer_ITR*table, int taille) {
    printf("List of pointers to table\n\n");
    printf("+----------------------+\n");
    printf("|    #     |Statement  |\n");
    printf("+----------------------+\n");
    
    for (int i = 0; i < taille; i++) {
        printf("|(%p)|(%p) |\n", table[i],&table[i] );
    }
    printf("+----------------------+\n");
}
void afficher_inderect_Triples(Pointer_ITR head,Pointer_ITR* table) {
    int i=0;
    printf("\n%-10s %-10s %-10s %-10s\n", "Adresse", "Op", "Arg1", "Arg2");
    printf("---------------------------------------------\n");
    while (head != NULL) {
        printf("%-10p %-10s ", &table[i], head->Val.Op);
        if (head->Val.Arg1.type==PTR_TYPEI)
        {
        printf("%-10p ",head->Val.Arg1.Arg.pt);   
        }
        else
        {
        printf("%-10s ",head->Val.Arg1.Arg.str);
        }
        if (head->Val.Arg2.type==PTR_TYPEI)
        {
        printf("%-10p\n",head->Val.Arg2.Arg.pt) ;   
        }
        else
        {
        printf("%-10s\n",head->Val.Arg2.Arg.str);
        }
        i++;
        head = head->Next;
    }
}