#include <stdio.h> 
#include <stdlib.h> 
typedef struct Node  
{ 
int coeff; 
int expo; 
struct Node *next; 
} Node; 
Node* createHeaderNode()  
{ 
Node *head = (Node *)malloc(sizeof(Node)); 
head->coeff = 0; 
head->expo = -1; 
head->next = head; 
return head; 
} 
void insertTerm(Node *head, int coeff, int expo)  
{ 
if (coeff == 0) return; 
Node *newNode = (Node *)malloc(sizeof(Node)); 
newNode->coeff = coeff; 
newNode->expo = expo; 
Node *curr = head; 
while (curr->next != head) { 
curr = curr->next; 
} 
curr->next = newNode; 
newNode->next = head; 
} 
void readPolynomial(Node *head)  
{ 
int n, coeff, expo; 
printf("Enter the number of terms in the polynomial: "); 
scanf("%d", &n); 
for (int i = 0; i < n; i++)  
{ 
printf("  Enter term %d (coefficient and exponent): ", i + 1); 
scanf("%d %d", &coeff, &expo); 
insertTerm(head, coeff, expo); 
} 
} 
void displayPolynomial(Node *head) 
{ 
if (head->next == head) { 
printf("0\n"); 
return; 
} 
Node *curr = head->next; 
int isFirst = 1; 
while (curr != head) 
{ 
if (curr->coeff > 0 && !isFirst) 
{ 
printf(" + "); 
} else if (curr->coeff < 0) { 
printf(" - "); 
} 
int absCoeff = abs(curr->coeff); 
if (curr->expo == 0)  
{ 
printf("%d", absCoeff); 
} else if (curr->expo == 1) { 
if (absCoeff == 1)  
printf("x"); 
else  
printf("%dx", absCoeff); 
} 
else { 
if (absCoeff == 1)  
printf("x^%d", curr->expo); 
else  
printf("%dx^%d", absCoeff, curr->expo); 
} 
isFirst = 0; 
curr = curr->next; 
} 
printf("\n"); 
} 
Node* addPolynomials(Node *poly1, Node *poly2)  
{ 
Node *polySum = createHeaderNode(); 
Node *p1 = poly1->next; 
Node *p2 = poly2->next; 
while (p1 != poly1 && p2 != poly2) 
{ 
} 
if (p1->expo == p2->expo) { 
int sumCoeff = p1->coeff + p2->coeff; 
if (sumCoeff != 0) { 
insertTerm(polySum, sumCoeff, p1->expo); 
} 
p1 = p1->next; 
p2 = p2->next; 
} else if (p1->expo > p2->expo) { 
insertTerm(polySum, p1->coeff, p1->expo); 
p1 = p1->next; 
} else { 
insertTerm(polySum, p2->coeff, p2->expo); 
p2 = p2->next; 
} 
} 
while (p1 != poly1) { 
insertTerm(polySum, p1->coeff, p1->expo); 
p1 = p1->next; 
} 
while (p2 != poly2) { 
insertTerm(polySum, p2->coeff, p2->expo); 
p2 = p2->next; 
} 
return polySum; 
void freeList(Node *head)  
{ 
if (head == NULL) return; 
Node *curr = head->next; 
while (curr != head) { 
Node *temp = curr; 
curr = curr->next; 
free(temp); 
} 
free(head); 
} 
int main()  
{ 
Node *POLY1 = createHeaderNode(); 
Node *POLY2 = createHeaderNode(); 
Node *POLYSUM = NULL; 
printf("=== POLYNOMIAL ADDITION USING CIRCULAR LINKED LIST ===\n\n"); 
printf("--- Input Polynomial 1 (POLY1) ---\n"); 
readPolynomial(POLY1); 
printf("\n--- Input Polynomial 2 (POLY2) ---\n"); 
readPolynomial(POLY2); 
printf("\n----------------------------------------------------\n"); 
printf("POLY1   : "); 
displayPolynomial(POLY1); 
printf("POLY2   : "); 
displayPolynomial(POLY2); 
POLYSUM = addPolynomials(POLY1, POLY2); 
printf("POLYSUM : "); 
displayPolynomial(POLYSUM); 
printf("----------------------------------------------------\n"); 
freeList(POLY1); 
freeList(POLY2); 
freeList(POLYSUM); 
return 0; 
}
