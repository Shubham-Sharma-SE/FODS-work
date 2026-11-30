#include <stdio.h>
#include <stdlib.h>

struct StudentInfo
{
    int rollNo;
    struct StudentInfo *left;
    struct StudentInfo *right;
};

struct Stack
{
    struct StudentInfo *data;
    struct Stack *next;
};

struct StudentInfo *root = NULL;
struct Stack *top = NULL;
void deleteNode(int rollNo);

/* STACK OPERATIONS */

void push(struct StudentInfo *node)
{
    struct Stack *newNode;

    newNode = (struct Stack *)malloc(sizeof(struct Stack));

    newNode->data = node;
    newNode->next = top;

    top = newNode;
}

struct StudentInfo *pop()
{
    struct Stack *temp;
    struct StudentInfo *node;

    if (top == NULL)
    {
        return NULL;
    }

    temp = top;
    node = top->data;

    top = top->next;

    free(temp);
    return node;
}

void clearStack()
{
    while (top != NULL)
    {
        pop();
    }
}

/* SEARCH IN BST */

struct StudentInfo *search(int rollNo)
{
    struct StudentInfo *temp = root;

    while (temp != NULL)
    {
        if (rollNo == temp->rollNo)
        {
            return temp;
        }
        else if (rollNo < temp->rollNo)
        {
            temp = temp->left;
        }
        else
        {
            temp = temp->right;
        }
    }

    return NULL;
}

/* CREATE / INSERT */

void createBinary(int rollNo)
{
    struct StudentInfo *newNode;
    struct StudentInfo *temp;
    struct StudentInfo *parent = NULL;

    if (search(rollNo) != NULL)
    {
        printf("Duplicate roll number not allowed\n");
        return;
    }

    newNode = (struct StudentInfo *)malloc(sizeof(struct StudentInfo));

    newNode->rollNo = rollNo;
    newNode->left = NULL;
    newNode->right = NULL;

    if (root == NULL)
    {
        root = newNode;
        printf("Student created successfully\n");
        return;
    }

    temp = root;

    while (temp != NULL)
    {
        parent = temp;

        if (rollNo < temp->rollNo)
        {
            temp = temp->left;
        }
        else
        {
            temp = temp->right;
        }
    }

    if (rollNo < parent->rollNo)
    {
        parent->left = newNode;
    }
    else
    {
        parent->right = newNode;
    }

    printf("Student created successfully\n");
}

/* RECURSIVE TRAVERSALS */

void inorderRecursive(struct StudentInfo *node)
{
    if (node != NULL)
    {
        inorderRecursive(node->left);
        printf("%d ", node->rollNo);
        inorderRecursive(node->right);
    }
}

void preorderRecursive(struct StudentInfo *node)
{
    if (node != NULL)
    {
        printf("%d ", node->rollNo);
        preorderRecursive(node->left);
        preorderRecursive(node->right);
    }
}

void postorderRecursive(struct StudentInfo *node)
{
    if (node != NULL)
    {
        postorderRecursive(node->left);
        postorderRecursive(node->right);
        printf("%d ", node->rollNo);
    }
}

/* ITERATIVE INORDER */

void inorderIterative()
{
    struct StudentInfo *node = root;

    while (node != NULL || top != NULL)
    {
        while (node != NULL)
        {
            push(node);
            node = node->left;
        }

        node = pop();

        printf("%d ", node->rollNo);

        node = node->right;
    }

    clearStack();
    printf("\n");
}

/* ITERATIVE PREORDER */

void preorderIterative()
{
    struct StudentInfo *node;

    if (root == NULL)
    {
        printf("Tree is empty\n");
        return;
    }

    push(root);

    while (top != NULL)
    {
        node = pop();

        printf("%d ", node->rollNo);

        if (node->right != NULL)
        {
            push(node->right);
        }

        if (node->left != NULL)
        {
            push(node->left);
        }
    }

    clearStack();
    printf("\n");
}

/* ITERATIVE POSTORDER */

void postorderIterative()
{
    struct StudentInfo *node;
    struct StudentInfo *previous = NULL;

    node = root;

    while (node != NULL || top != NULL)
    {
        while (node != NULL)
        {
            push(node);
            node = node->left;
        }

        node = top->data;

        if (node->right != NULL && node->right != previous)
        {
            node = node->right;
        }
        else
        {
            printf("%d ", node->rollNo);

            previous = node;
            pop();

            node = NULL;
        }
    }

    clearStack();
    printf("\n");
}

/* UPDATE */

void update(int oldRollNo, int newRollNo)
{
    if (search(oldRollNo) == NULL)
    {
        printf("Student not found\n");
        return;
    }

    if (oldRollNo != newRollNo && search(newRollNo) != NULL)
    {
        printf("New roll number already exists\n");
        return;
    }

    if (oldRollNo == newRollNo)
    {
        printf("Roll number is unchanged\n");
        return;
    }

    deleteNode(oldRollNo);

    createBinary(newRollNo);

    printf("Student updated successfully\n");
}

// /* FIND MINIMUM NODE */

// struct StudentInfo *findMinimum(struct StudentInfo *node)
// {
//     while (node->left != NULL)
//     {
//         node = node->left;
//     }

//     return node;
// }

/* DELETE */

void deleteNode(int rollNo)
{
    struct StudentInfo *curr = root;
    struct StudentInfo *parent = NULL;

    while (curr != NULL && curr->rollNo != rollNo)
    {
        parent = curr;
        if (rollNo < curr->rollNo)
            curr = curr->left;
        else
            curr = curr->right;
    }


    if (curr == NULL)
    {
        printf("Student not found\n");
        return;
    }


    if (curr->left != NULL && curr->right != NULL)
    {
        struct StudentInfo *succParent = curr;
        struct StudentInfo *succ = curr->right;

       
        while (succ->left != NULL)
        {
            succParent = succ;
            succ = succ->left;
        }

        curr->rollNo = succ->rollNo;

        curr = succ;
        parent = succParent;
    }

    
    struct StudentInfo *child;

    if (curr->left != NULL)
        child = curr->left;
    else
        child = curr->right; 

    
    if (parent == NULL)
    {
        root = child;
    }
   
    else if (parent->left == curr)
    {
        parent->left = child;
    }
    else
    {
        parent->right = child;
    }

    free(curr);
    printf("Student deleted successfully\n");
}

/* READ ALL TRAVERSALS */

void readTree()
{
    if (root == NULL)
    {
        printf("Tree is empty\n");
        return;
    }

    printf("\nInorder Iterative: ");
    inorderIterative();

    printf("Preorder Iterative: ");
    preorderIterative();

    printf("Postorder Iterative: ");
    postorderIterative();

    printf("Inorder Recursive: ");
    inorderRecursive(root);
    printf("\n");

    printf("Preorder Recursive: ");
    preorderRecursive(root);
    printf("\n");

    printf("Postorder Recursive: ");
    postorderRecursive(root);
    printf("\n");
}

/* MAIN */

int main()
{
    int choice;
    int rollNo;
    int newRollNo;

    do
    {
        printf("\n1. Create\n");
        printf("2. Read\n");
        printf("3. Update\n");
        printf("4. Delete\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            printf("Invalid choice\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                printf("Enter roll number: ");

                if (scanf("%d", &rollNo) != 1)
                {
                    while (getchar() != '\n');
                    printf("Invalid roll number\n");
                    break;
                }

                createBinary(rollNo);
                break;

            case 2:
                readTree();
                break;

            case 3:
                printf("Enter roll number to update: ");

                if (scanf("%d", &rollNo) != 1)
                {
                    while (getchar() != '\n');
                    printf("Invalid roll number\n");
                    break;
                }

                printf("Enter new roll number: ");

                if (scanf("%d", &newRollNo) != 1)
                {
                    while (getchar() != '\n');
                    printf("Invalid roll number\n");
                    break;
                }

                update(rollNo, newRollNo);
                break;

            case 4:
                printf("Enter roll number to delete: ");

                if (scanf("%d", &rollNo) != 1)
                {
                    while (getchar() != '\n');
                    printf("Invalid roll number\n");
                    break;
                }

                deleteNode(rollNo);
                break;

            case 5:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while (choice != 5);

    return 0;
}