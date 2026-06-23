
typedef struct  Node_ITR* Pointer_ITR ;
typedef struct ITRIPLE Typeelem_ITR;
typedef enum {
     STR_TYPEI,   // "a", "b", etc.
     PTR_TYPEI    // pointeur vers une instruction précédente
 } ValueTypeI;
 
 typedef struct ArgumentI {
     ValueTypeI type;
     union {
         char str[20];           // ex: "a", "x", "t1"
         Pointer_ITR* pt;  // ex: pointeur vers une autre instruction triple
     } Arg;
 } ArgumentI;
struct ITRIPLE
{
 char  Op[20];   
 ArgumentI Arg1;
 ArgumentI Arg2;
};
struct Node_ITR  
{
 Typeelem_ITR Val ;
 Pointer_ITR Next ;
} ;// on d�finit la strcuture du maillon
void Allocate_ITR (Pointer_ITR *P) // allouer un espace et retourner son adresse
{
*P = (struct Node_ITR *) malloc( sizeof( struct Node_ITR)) ;
(*P)->Next = NULL;
}


void Free_ITR ( Pointer_ITR P) // TRb�rer l'espace d�ja allou�
{ free (P);}

Pointer_ITR Next_ITR( Pointer_ITR P) // retourner l'adresse du prochain �l�ment contenu dans le maillon P
{ return( P->Next ) ; }


Typeelem_ITR Value_ITR( Pointer_ITR P) // retourner l'information contenue dans le maillon P
{ return( P->Val) ; }

void Assign_val_ITR(Pointer_ITR P, Typeelem_ITR Val) // affecter l'information au champ vam du maillon P
{
P->Val = Val ;
}

void Assign_adr_ITR( Pointer_ITR P, Pointer_ITR Q)// TRer P � une autre adresse
{
P->Next = Q ;
}
void Display_listI(Pointer_ITR P) // procedure permettant d'afficher une llC
{
	Pointer_ITR iter;
	iter=P;
	printf("\nValue \t Current Address \t Next Adress \n");
		while(iter!=NULL)
		{
			printf("\t @Current=%p \t @Next=%p \n", iter, Next_ITR(iter));
			iter=Next_ITR(iter);
		}

}