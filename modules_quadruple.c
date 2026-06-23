
void insert_node(Pointer_Li *Head,Pointer_Li newnode ){
 
    if (*Head==NULL){
     *Head=newnode;
    }
    else{
        Pointer_Li tmp=*Head;
        while(tmp->Next!=NULL){
            tmp=tmp->Next;
        }
        tmp->Next= newnode;
        
    }
}
int calculate_space(const char *exp) {
    int count = 0;
    for (int i = 0; exp[i]; i++) {
        if (exp[i] == ' ') count++;
    }
    return count;
}
//------------------------------------------------------------------------------------------------
Typeelem_Li* parse_expression(char *exp, Typeelem_Li* q) {
    // Initialiser tous les champs à vide
    q->Result[0] = '\0';
    q->Arg1[0] = '\0';
    q->Arg2[0] = '\0';
    q->Op[0] = '\0';
    
    int spaces = calculate_space(exp);
    char *token = strtok(exp, " ");
    
    if (token!=NULL) {
        strncpy(q->Result, token, 19);
    }
    token = strtok(NULL, " "); // devrait être ":="
    
    char tmp[20];
    
    // Cas simple : t := x
    if (spaces == 2) {
        token = strtok(NULL, " ");
        if (token!=NULL) strncpy(q->Arg1, token, 19);
        strncpy(q->Op, ":=", 9);
        return q;
    }else if (spaces ==4){
        
        // Cas opération : t := a + b
        token = strtok(NULL, " ");
        if (token!=NULL) strncpy(q->Arg1, token, 19);
        
        token = strtok(NULL, " ");
        if (token!=NULL) strncpy(q->Op, token, 9);
        
        token = strtok(NULL, " ");
        if (token!=NULL) strncpy(q->Arg2, token, 19);
        if (q->Arg2[0]=='\0'){
            strcpy(tmp, q->Arg1);
            strcpy(q->Arg1, q->Op);
            strcpy(q->Op, tmp);
        };
        
        return q;
    }
    return q;
}
void creat_ligne(Pointer_Li *H, Pointer_Q Q)
{
Pointer_Li node;
Typeelem_Q  LIGNE;  
Allocate_Li(&node);
Dequeue(Q,&LIGNE);
parse_expression( LIGNE,& node->Val);
insert_node( H, node);
}
  