#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char title[30], author[30], status[15];
    float price;
} Book;

// c(i). Create and allocate memory
Book* create(int *n) {
    printf("Enter N: "); scanf("%d", n);
    Book *b = (Book*) malloc((*n) * sizeof(Book));
    for(int i=0; i<*n; i++) {
        b[i].id = i + 1; // Auto-assign simple sequential IDs
        printf("Enter Title, Author, Price for Book %d:\n", b[i].id);
        scanf("%s %s %f", b[i].title, b[i].author, &b[i].price);
        strcpy(b[i].status, "Available");
    }
    return b;
}

// c(ii). Display all records
void display(Book *b, int n) {
    printf("\nID\tTitle\tAuthor\tPrice\tStatus\n");
    for(int i=0; i<n; i++)
        printf("%d\t%s\t%s\t%.2f\t%s\n", b[i].id, b[i].title, b[i].author, b[i].price, b[i].status);
}

// c(iii). Search by ID
int search(Book *b, int n, int id) {
    for(int i=0; i<n; i++) if(b[i].id == id) return i;
    return -1;
}

// c(iv). Issue Book
void issueBook(Book *b, int n) {
    int id; printf("Enter Book ID to Issue: "); scanf("%d", &id);
    int idx = search(b, n, id);
    if(idx == -1) printf("Not found!\n");
    else if(strcmp(b[idx].status, "Available") == 0) { strcpy(b[idx].status, "Issued"); printf("Issued!\n"); }
    else printf("Already Issued!\n");
}

// c(v). Return Book
void returnBook(Book *b, int n) {
    int id; printf("Enter Book ID to Return: "); scanf("%d", &id);
    int idx = search(b, n, id);
    if(idx == -1) printf("Not found!\n");
    else if(strcmp(b[idx].status, "Issued") == 0) { strcpy(b[idx].status, "Available"); printf("Returned!\n"); }
    else printf("Already Available!\n");
}

int main() {
    int n = 0, ch, idx;
    Book *lib = NULL;
    while(1) {
        printf("\n1.Add 2.Disp 3.Search 4.Issue 5.Return 6.Exit\nChoice: ");
        scanf("%d", &ch);
        if(ch == 1) { free(lib); lib = create(&n); }
        else if(ch == 2) display(lib, n);
        else if(ch == 3) {
            printf("Enter ID: "); scanf("%d", &ch);
            idx = search(lib, n, ch);
            if(idx != -1) printf("Found: %s by %s\n", lib[idx].title, lib[idx].author);
            else printf("Not Found\n");
        }
        else if(ch == 4) issueBook(lib, n);
        else if(ch == 5) returnBook(lib, n);
        else { free(lib); exit(0); }
    }
}
