#include <stdio.h> 
#include <stdlib.h> 
 
#define MAX_QUEUE 100 
 
typedef struct TreeNode { 
    int data; 
    struct TreeNode *left; 
    struct TreeNode *right; 
} TreeNode; 
 
TreeNode* createNode(int val) { 
    TreeNode *newNode = (TreeNode *)malloc(sizeof(TreeNode)); 
    newNode->data = val; 
    newNode->left = NULL; 
    newNode->right = NULL; 
    return newNode; 
} 
 
TreeNode* createTree() { 
    int n, val; 
    printf("Enter the number of nodes to insert: "); 
    scanf("%d", &n); 
 
    if (n <= 0) { 
        printf("Invalid node count!\n"); 
        return NULL; 
    } 
 
    printf("Enter value for node 1 (Root): "); 
    scanf("%d", &val); 
 
    TreeNode *root = createNode(val); 
 
    TreeNode *queue[MAX_QUEUE]; 
    int front = 0, rear = 0; 
    queue[rear++] = root; 
 
    int count = 1; 
    while (front < rear && count < n) { 
        TreeNode *curr = queue[front++]; 
 
        if (count < n) { 
            printf("Enter left child of %d: ", curr->data); 
            scanf("%d", &val); 
            curr->left = createNode(val); 
            queue[rear++] = curr->left; 
            count++; 
        } 
 
        if (count < n) { 
            printf("Enter right child of %d: ", curr->data); 
            scanf("%d", &val); 
            curr->right = createNode(val); 
            queue[rear++] = curr->right; 
            count++; 
        } 
    } 
 
    printf("\nBinary Tree created successfully with %d nodes.\n", n); 
    return root; 
} 
 
void preorder(TreeNode *root) { 
    if (root != NULL) { 
        printf("%d ", root->data); 
        preorder(root->left); 
        preorder(root->right); 
    } 
} 
 
void inorder(TreeNode *root) { 
    if (root != NULL) { 
        inorder(root->left); 
        printf("%d ", root->data); 
        inorder(root->right); 
    } 
} 
 
void postorder(TreeNode *root) { 
    if (root != NULL) { 
        postorder(root->left); 
        postorder(root->right); 
        printf("%d ", root->data); 
    } 
} 
 
void freeTree(TreeNode *root) { 
    if (root != NULL) { 
        freeTree(root->left); 
        freeTree(root->right); 
        free(root); 
    } 
} 
 
int main() { 
    TreeNode *root = NULL; 
    int choice; 
 
    while (1) { 
        printf("\n========= BINARY TREE MENU =========\n"); 
        printf("1. Create Binary Tree\n"); 
        printf("2. Display Preorder Traversal\n"); 
        printf("3. Display Inorder Traversal\n"); 
        printf("4. Display Postorder Traversal\n"); 
        printf("5. Exit\n"); 
        printf("Enter your choice (1-5): "); 
 
        if (scanf("%d", &choice) != 1) { 
            printf("Invalid input! Exiting program.\n"); 
            break; 
        } 
 
        switch (choice) { 
            case 1: 
                if (root != NULL) { 
                    freeTree(root); 
                    root = NULL; 
                } 
                root = createTree(); 
                break; 
 
            case 2: 
                if (root == NULL) { 
                    printf("\nTree is empty! Please create a tree first.\n"); 
                } else { 
                    printf("\nPreorder Traversal: "); 
                    preorder(root); 
                    printf("\n"); 
                } 
                break; 
 
            case 3: 
                if (root == NULL) { 
                    printf("\nTree is empty! Please create a tree first.\n"); 
                } else { 
                    printf("\nInorder Traversal: "); 
                    inorder(root); 
                    printf("\n"); 
                } 
                break; 
 
            case 4: 
                if (root == NULL) { 
                    printf("\nTree is empty! Please create a tree first.\n"); 
                } else { 
                    printf("\nPostorder Traversal: "); 
                    postorder(root); 
                    printf("\n"); 
                } 
                break; 
 
            case 5: 
                if (root != NULL) { 
                    freeTree(root); 
                } 
                printf("Exiting program. Goodbye!\n"); 
                return 0; 
 
            default: 
                printf("Invalid choice! Please choose between 1 and 5.\n"); 
        } 
    } 
 
    if (root != NULL) { 
        freeTree(root); 
    } 
    return 0; 
} 
