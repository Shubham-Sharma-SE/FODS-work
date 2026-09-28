#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left;
    struct node *right;
};

struct stack
{
    struct node *treeNode;
    struct stack *next;
};

struct node *root = NULL;
struct stack *top = NULL;

void push(struct node *tNode)
{
    struct stack *newStackNode;

    newStackNode = (struct stack *)malloc(sizeof(struct stack));
    newStackNode->treeNode = tNode;
    newStackNode->next = top;
    top = newStackNode;
}

struct node *pop()
{
    struct stack *temp;
    struct node *poppedNode;

    if(top == NULL)
    {
        return NULL;
    }

    temp = top;
    poppedNode = temp->treeNode;
    top = top->next;

    free(temp);

    return poppedNode;
}

int isStackEmpty()
{
    if(top == NULL)
    {
        return 1;
    }

    return 0;
}

struct node *createNode(int val)
{
    struct node *newnode;

    newnode = (struct node *)malloc(sizeof(struct node));

    newnode->data = val;
    newnode->left = NULL;
    newnode->right = NULL;

    return newnode;
}

void Insert(int data)
{
    struct node *newnode;
    struct node *temp;
    struct node *parent;

    newnode = createNode(data);
    temp = root;
    parent = NULL;

    if(root == NULL)
    {
        root = newnode;
        printf("Node inserted successfully\n");
        return;
    }

    while(temp != NULL)
    {
        parent = temp;

        if(data < temp->data)
        {
            temp = temp->left;
        }
        else if(data > temp->data)
        {
            temp = temp->right;
        }
        else
        {
            printf("Duplicate values not allowed in BST!\n");
            free(newnode);
            return;
        }
    }

    if(data < parent->data)
    {
        parent->left = newnode;
    }
    else
    {
        parent->right = newnode;
    }

    printf("Node inserted successfully\n");
}

struct node *Search(int data)
{
    struct node *temp;

    temp = root;

    while(temp != NULL)
    {
        if(data == temp->data)
        {
            return temp;
        }

        if(data < temp->data)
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

void inorder()
{
    struct node *curr;

    curr = root;

    while(curr != NULL || isStackEmpty() == 0)
    {
        while(curr != NULL)
        {
            push(curr);
            curr = curr->left;
        }

        curr = pop();

        printf("%d ", curr->data);

        curr = curr->right;
    }

    printf("\n");
}

void preorder()
{
    struct node *curr;

    if(root == NULL)
    {
        return;
    }

    push(root);

    while(isStackEmpty() == 0)
    {
        curr = pop();

        printf("%d ", curr->data);

        if(curr->right != NULL)
        {
            push(curr->right);
        }

        if(curr->left != NULL)
        {
            push(curr->left);
        }
    }

    printf("\n");
}

void postorder()
{
    struct node *curr;
    struct node *lastVisited;
    struct node *peekNode;

    curr = root;
    lastVisited = NULL;

    while(curr != NULL || isStackEmpty() == 0)
    {
        if(curr != NULL)
        {
            push(curr);
            curr = curr->left;
        }
        else
        {
            peekNode = top->treeNode;

            if(peekNode->right != NULL &&
               lastVisited != peekNode->right)
            {
                curr = peekNode->right;
            }
            else
            {
                printf("%d ", peekNode->data);
                lastVisited = pop();
                curr = NULL;
            }
        }
    }

    printf("\n");
}

void readTree()
{
    if(root == NULL)
    {
        printf("Tree is empty.\n");
        return;
    }

    printf("Inorder: ");
    inorder();

    printf("Preorder: ");
    preorder();

    printf("Postorder: ");
    postorder();
}

void DeleteNode(int data)
{
    struct node *curr;
    struct node *parent;
    struct node *succParent;
    struct node *succ;
    struct node *child;

    curr = root;
    parent = NULL;

    if(root == NULL)
    {
        printf("Tree is empty\n");
        return;
    }

    while(curr != NULL && curr->data != data)
    {
        parent = curr;

        if(data < curr->data)
        {
            curr = curr->left;
        }
        else
        {
            curr = curr->right;
        }
    }

    if(curr == NULL)
    {
        printf("Node not found in tree.\n");
        return;
    }

    if(curr->left != NULL && curr->right != NULL)
    {
        succParent = curr;
        succ = curr->right;

        while(succ->left != NULL)
        {
            succParent = succ;
            succ = succ->left;
        }

        curr->data = succ->data;

        curr = succ;
        parent = succParent;
    }

    if(curr->left != NULL)
    {
        child = curr->left;
    }
    else
    {
        child = curr->right;
    }

    if(parent == NULL)
    {
        root = child;
    }
    else if(parent->left == curr)
    {
        parent->left = child;
    }
    else
    {
        parent->right = child;
    }

    free(curr);

    printf("Node deleted successfully\n");
}

int getValidInteger(int *value)
{
    if(scanf("%d", value) != 1)
    {
        printf("Invalid input! Please enter an integer value.\n");

        while(getchar() != '\n');

        return 0;
    }

    return 1;
}

void UpdateNode(int oldData)
{
    int newData;
    struct node *temp;

    temp = Search(oldData);

    if(temp == NULL)
    {
        printf("Node to update not found.\n");
        return;
    }

    printf("Enter new value: ");

    if(!getValidInteger(&newData))
    {
        return;
    }

    if(Search(newData) != NULL)
    {
        printf("Duplicate values not allowed in BST!\n");
        return;
    }

    DeleteNode(oldData);
    Insert(newData);

    printf("Node updated successfully!\n");
}

int main()
{
    int choice;
    int data;

    do
    {
        printf("\n1. Create\n");
        printf("2. Read\n");
        printf("3. Update\n");
        printf("4. Delete\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");

        if(!getValidInteger(&choice))
        {
            continue;
        }

        switch(choice)
        {
            case 1:
                printf("Enter data to insert: ");

                if(getValidInteger(&data))
                {
                    Insert(data);
                }

                break;

            case 2:
                readTree();
                break;

            case 3:
                printf("Enter data to update: ");

                if(getValidInteger(&data))
                {
                    UpdateNode(data);
                }

                break;

            case 4:
                printf("Enter data to delete: ");

                if(getValidInteger(&data))
                {
                    DeleteNode(data);
                }

                break;

            case 5:
                printf("Exiting program.\n");
                return 0;

            default:
                printf("Invalid choice\n");
        }

    } while(choice != 5);

    return 0;
}
