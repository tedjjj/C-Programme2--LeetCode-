int is_operator(char *exp) {

    if (exp == NULL || exp[0] == '\0') return 0;



    return strcmp(exp, "+") == 0 || strcmp(exp, "-") == 0 ||
           strcmp(exp, "*") == 0 || strcmp(exp, "/") == 0 ||
           strcmp(exp, "uminus") == 0;
}
int is_operator_char(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}
void clean_line( char *current, char *cleaned) {
    int j = 0;

    for (int i = 0; current[i];) {

        if (isspace(current[i])) {

            i++;

            continue;

        }



        // Handle := operator

        if (current[i] == ':' && current[i + 1] == '=') {

            cleaned[j++] = ' ';

            cleaned[j++] = ':';

            cleaned[j++] = '=';

            cleaned[j++] = ' ';

            i += 2;

        }

        else if (strncmp(&current[i], "sqrt",4)==0) {

            strcpy(&cleaned[j]," sqrt ");

            j=j+6;

            i=i+4;

        }

        // Handle uminus (check whole string from current position)

        else if (strncmp(&current[i], "uminus", 6) == 0) {

            strcpy(&cleaned[j], " uminus ");

            j =j+8;

            i =i+6;

        }

        // Handle single-char operators

        else if (is_operator_char(current[i])) {

            cleaned[j++] = ' ';

            cleaned[j++] = current[i];

            cleaned[j++] = ' ';

            i++;

        }

        // Normal characters (variables, numbers, etc.)

        else {

            cleaned[j++] = current[i++];

        }

    }

    cleaned[j] = '\0';

}

Pointer_Q lireFichierText(char* nomFichier) {
    FILE *fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d’ouvrir le fichier %s\n", nomFichier);
        return NULL;
    }

    Pointer_Q TEXT;
    Create_Queue(&TEXT);

    char ligne[50];     
    char current[50]; 

    while (fgets(ligne, sizeof(ligne), fichier)) {
        clean_line(ligne, current);

        //
        char *copie = strdup(current); 
        if (copie == NULL) {
            printf("Erreur allocation mémoire\n");
            fclose(fichier);
            return TEXT; 
        }

        Enqueue(TEXT, copie);
    }

    fclose(fichier);
    return TEXT;
}