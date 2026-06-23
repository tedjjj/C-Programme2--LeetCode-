
int est_temporaire(char* ligne) {
    return ligne[0] == 't' && isdigit(ligne[1]);
}
int index_X(char * ligne)
{
return atoi(ligne+1);
}
void ajouter_Triple_Table(Pointer_TR** table, int* taille, Pointer_TR nouvelle) {
    Pointer_TR* temp = realloc(*table, (*taille + 1) * sizeof(Pointer_TR));
    if (temp == NULL) {
        printf("Erreur d'allocation mémoire\n");
        exit(1);
    }

    *table = temp;
    (*table)[*taille] = nouvelle;  
    (*taille)++;
}
void remplir_tableau(Pointer_TR** tabl, char* ligne, Pointer_TR H, int* taille) {
    char* token = strtok(ligne, " ");
    if (token == NULL) {
        printf("ligne vide ou strtok a échoué\n");
        return;
    }

 

    if (est_temporaire(token)) {
        ajouter_Triple_Table(tabl, taille, H);
    }
}
    void implemnt_argument(Pointer_TR node, char *ligne, int spaces, Pointer_TR* tabl) {
        char *token;
        char res[20] = "", arg1[20] = "", arg2[20] = "", op[20] = "";

    
        // Extraire les tokens
        token = strtok(ligne, " "); // res
        if (token) strcpy(res, token);
    
        token = strtok(NULL, " "); // :=
        if (token == NULL) return;
    
        token = strtok(NULL, " "); // arg1 ou op
        if (token == NULL) return;
        strcpy(arg1, token);
    
        if (spaces == 2) {
            strcpy(node->Val.Arg1.Arg.str, res);
            strcpy(node->Val.Arg2.Arg.str,arg1);
            node->Val.Arg1.type=  STR_TYPE;
            node->Val.Arg2.type=  STR_TYPE;
            if (est_temporaire(arg1)) {
                int idx = index_X(arg1);
                node->Val.Arg2.Arg.pt = tabl[idx-1];
                node->Val.Arg2.type=  PTR_TYPE;
            }
            if (est_temporaire(res))
            {
              int index=index_X(res);
              printf("index %d",index);
              node->Val.Arg1.Arg.pt = tabl[index-1];
              node->Val.Arg1.type=  PTR_TYPE;
            }
            

        }
        else if (spaces == 4) {
            if ((strcmp(node->Val.Op, "sqrt") != 0 && strcmp(node->Val.Op, "uminus") != 0))
            {
            token = strtok(NULL, " ");
            token = strtok(NULL, " "); 
            if (token) strcpy(arg2, token);
            strcpy(node->Val.Arg1.Arg.str, arg1);
            strcpy(node->Val.Arg2.Arg.str, arg2);
            node->Val.Arg1.type=  STR_TYPE;
            node->Val.Arg2.type=  STR_TYPE;
    
            if (est_temporaire(arg1)) {
                int idx = index_X(arg1);
                node->Val.Arg1.Arg.pt = tabl[idx-1];
                node->Val.Arg1.type=  PTR_TYPE;
            }
            if (est_temporaire(arg2)) {
                int idx = index_X(arg2);
                node->Val.Arg2.Arg.pt = tabl[idx-1];
                node->Val.Arg2.type=  PTR_TYPE;
            }
        }
        else
        {
        if (strcmp(node->Val.Op, "sqrt") == 0)
        {
            strcpy(node->Val.Arg2.Arg.str, " ");
            token = strtok(NULL, " "); 
            int len = strlen(token);
            token[len - 1] = '\0';    
            memmove(token, token + 1, len - 1);
            strcpy(node->Val.Arg1.Arg.str, token);
            node->Val.Arg1.type=  STR_TYPE;
        if(est_temporaire(token))
        {
            int idx = index_X(token);
            node->Val.Arg1.Arg.pt = tabl[idx-1];
            node->Val.Arg1.type=  PTR_TYPE;
        }
        }
        else
        {
            strcpy(node->Val.Arg2.Arg.str, " ");
            token = strtok(NULL, " ");
            strcpy(node->Val.Arg1.Arg.str, token);
            node->Val.Arg1.type=  STR_TYPE;
            if(est_temporaire(token))
        {
            int idx = index_X(token);
            node->Val.Arg1.Arg.pt = tabl[idx-1];
            node->Val.Arg1.type=  PTR_TYPE;
        }
        }
        
        }
        
        }
    }
void insert_nodes(Pointer_TR *Head,Pointer_TR newnode ){
    if (*Head==NULL){
     *Head=newnode;
    }
    else{
        Pointer_TR tmp=*Head;
        while(tmp->Next!=NULL){
            tmp=tmp->Next;
        }
        tmp->Next= newnode;
        
    }
}

Pointer_TR creatllc_Op(Pointer_Q Q,Pointer_TR** tabl,int* taille)
{
    char* ligne; 
    Pointer_TR H = NULL;
    int spaces;
    Pointer_TR node;
    char ligne_copie[25];
    char ligne_c[25];
    while (!Empty_Queue(Q))
    {
        Dequeue(Q, &ligne); 
        spaces = calculate_space(ligne);
        strncpy(ligne_c, ligne, sizeof(ligne_c));
       Allocate_TR(&node);
       strncpy(ligne_copie, ligne, sizeof(ligne_copie));
        remplir_tableau(tabl,ligne_copie,node,taille);
        if (node == NULL) {
            printf("Erreur d'allocation mémoire.\n");
            exit(1);
        }

        node->Val.Op[0] = '\0';
        char* token = strtok(ligne, " "); 

        if (spaces == 2) {
            token = strtok(NULL, " "); 
             strncpy(node->Val.Op, token,20);
        }
        else if (spaces == 4) {
            token = strtok(NULL, " "); 
            token = strtok(NULL, " ");
            strcpy(node->Val.Op,token);
             if ((strcmp(node->Val.Op, "sqrt") != 0 && strcmp(node->Val.Op, "uminus") != 0))
            {
                token = strtok(NULL, " ");
                strcpy(node->Val.Op,token);
            }
            
        }
        
    implemnt_argument(node,ligne_c,spaces,*tabl);
        insert_nodes(&H, node);


    }

    return H;
}