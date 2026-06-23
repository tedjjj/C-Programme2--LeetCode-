
/** Impl�mentation **\: TRSTE DE ENTIERS**/
#define True 1
#define False 0
typedef struct  Node_TR* Pointer_TR ;
typedef struct TRIPLE Typeelem_TR;
typedef enum {
     STR_TYPE,   // "a", "b", etc.
     PTR_TYPE    // pointeur vers une instruction précédente
 } ValueType;
 
 typedef struct Argument {
     ValueType type;
     union {
         char str[20];           // ex: "a", "x", "t1"
         Pointer_TR pt;  // ex: pointeur vers une autre instruction triple
     } Arg;
 } Argument;
struct TRIPLE
{
 char  Op[20];   
 Argument Arg1;
 Argument Arg2;
};
struct Node_TR  
{
 Typeelem_TR Val ;
 Pointer_TR Next ;
} ;// on d�finit la strcuture du maillon
void Allocate_TR (Pointer_TR *P) // allouer un espace et retourner son adresse
{
*P = (struct Node_TR *) malloc( sizeof( struct Node_TR)) ;
(*P)->Next = NULL;
}


void Free_TR ( Pointer_TR P) // TRb�rer l'espace d�ja allou�
{ free (P);}

Pointer_TR Next_TR( Pointer_TR P) // retourner l'adresse du prochain �l�ment contenu dans le maillon P
{ return( P->Next ) ; }


Typeelem_TR Value_TR( Pointer_TR P) // retourner l'information contenue dans le maillon P
{ return( P->Val) ; }

void Assign_val_TR(Pointer_TR P, Typeelem_TR Val) // affecter l'information au champ vam du maillon P
{
P->Val = Val ;
}

void Assign_adr_TR( Pointer_TR P, Pointer_TR Q)// TRer P � une autre adresse
{
P->Next = Q ;
}
void Display_list(Pointer_TR P) // procedure permettant d'afficher une llC
{
	Pointer_TR iter;
	iter=P;
	printf("\nValue \t Current Address \t Next Adress \n");
		while(iter!=NULL)
		{
			printf("\t @Current=%p \t @Next=%p \n", iter, Next_TR(iter));
			iter=Next_TR(iter);
		}

}