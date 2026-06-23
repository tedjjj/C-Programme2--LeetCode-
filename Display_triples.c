

void afficherTriples(Pointer_TR head) {
    printf("\n%-10s %-10s %-10s %-10s\n", "Adresse", "Op", "Arg1", "Arg2");
    printf("---------------------------------------------\n");
    while (head != NULL) {
        printf("%-10p %-10s ", head, head->Val.Op);
        if (head->Val.Arg1.type==PTR_TYPE)
        {
        printf("%-10p ",head->Val.Arg1.Arg.pt);   
        }
        else
        {
        printf("%-10s ",head->Val.Arg1.Arg.str);
        }
        if (head->Val.Arg2.type==PTR_TYPE)
        {
        printf("%-10p\n",head->Val.Arg2.Arg.pt) ;   
        }
        else
        {
        printf("%-10s\n",head->Val.Arg2.Arg.str);
        }
        
        head = head->Next;
    }
}