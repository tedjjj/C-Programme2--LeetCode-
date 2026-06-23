
void afficherQuadruples(  Pointer_Li head) {
    printf("\n%-10s %-10s %-10s %-10s %-20s\n", "Adresse", "Op", "Arg1", "Arg2", "Result");
    printf("---------------------------------------------------------------\n");

    int adresse = 0;
    while (head != NULL) {
        printf("%-10p %-10s %-10s %-10s %-20s\n", head, head->Val.Op, head->Val.Arg1, head->Val.Arg2, head->Val.Result);
        adresse++;
        head = head->Next;
    }
}