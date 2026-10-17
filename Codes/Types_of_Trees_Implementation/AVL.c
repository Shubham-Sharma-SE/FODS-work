//AVL tree CRUD operations implementation in c
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    int height;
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

    if (top == NULL)
    {
        return NULL;
    }

    temp = top;
    poppedNode = temp->treeNode;
    top = top->next;
    free(temp);

    return poppedNode;
}

struct node *peek()
{
    if (top == NULL)
    {
        return NULL;
    }
    return top->treeNode;
}

int isStackEmpty()
{
    if (top == NULL)
    {
        return 1;
    }
    return 0;
}

int max(int a, int b) //finds larger number
{
    if (a > b)
    {
        return a;
    }
    return b;
}

int getHeight(struct node *n) //recieves a pointer to the node
{
    if (n == NULL)  //if the pointer is null
    {
        return -1;
    }
    return n->height; //returns stored height
}

int getBalanceFactor(struct node *n)
{
    if (n == NULL)
    {
        return 0;
    }
    return getHeight(n->left) - getHeight(n->right);
}

void updateHeight(struct node *n)
{
    if (n != NULL)
    {
        n->height = 1 + max(getHeight(n->left), getHeight(n->right));
    }
}

struct node *createNode(int val)
{
    struct node *newnode;
    newnode = (struct node *)malloc(sizeof(struct node));
    newnode->data = val;
    newnode->height = 0;
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

struct node *rightRotate(struct node *n) //right rotate means rotating the tree in clockwise direction, left child becomes the new root of the subtree
{
    struct node *child; //stores the left child of the node to be rotated
    child = n->left;
    n->left = child->right;
    child->right = n;

    updateHeight(n);
    updateHeight(child);

    return child;
}
//LR (Left Right Imbalance) - first left rotate the left child, then right rotate the node
//RL (Right Left Imbalance) - first right rotate the right child, then left rotate the node

struct node *leftRotate(struct node *n) //Left rotate means rotating the tree in anticlocwise direction, right child becomes the new root of the subtree
{
    struct node *child;
    child = n->right;
    n->right = child->left;
    child->left = n;

    updateHeight(n);
    updateHeight(child);

    return child;
}

void Insert(int data)
{
    struct node *newnode; // Pointer to the new node to be inserted
    struct node *temp; // Pointer to traverse the tree
    struct node *parent; // Pointer to keep track of the parent node
    struct node *curr; // Pointer to the current node being processed during rebalancing
    struct node *rebalanced; // Pointer to the node that has been rebalanced after insertion
    struct node *grandParent; //Points to the grandparent of the current node being processed during rebalancing
    int bf; // Variable to store the balance factor of the current node

    newnode = createNode(data);
    temp = root;
    parent = NULL;

    if (root == NULL)
    {
        root = newnode;
        printf("Node inserted successfully\n");
        return;
    }

    while (temp != NULL) //traversing
    {
        parent = temp; // Parent node is the last non-null node encountered
        push(parent);

        if (data < temp->data) 
        {
            temp = temp->left;
        }
        else if (data > temp->data)
        {
            temp = temp->right;
        }
        else
        {
            printf("Duplicate values not allowed in AVL tree!\n");
            free(newnode);//duplicate node gets deleted
            while (!isStackEmpty())
            {
                pop();//pops the newly inserted duplicate node 
            }
            return;
        }
    }

    if (data < parent->data)
    {
        parent->left = newnode; // Insert the new node as the left child of the parent
    }
    else
    {
        parent->right = newnode; // Insert the new node as the right child of the parent
    }

    while (!isStackEmpty())
    {
        curr = pop(); // Get the current node from the stack for rebalancing
        updateHeight(curr);
        bf = getBalanceFactor(curr); 
        rebalanced = curr;

        if (bf > 1)
        {
            if (data < curr->left->data) 
            {
                rebalanced = rightRotate(curr);
            }
            else
            {
                curr->left = leftRotate(curr->left);
                rebalanced = rightRotate(curr);
            }
        }
        else if (bf < -1)
        {
            if (data > curr->right->data)
            {
                rebalanced = leftRotate(curr);
            }
            else
            {
                curr->right = rightRotate(curr->right);
                rebalanced = leftRotate(curr);
            }
        }

        if (rebalanced != curr)//checks if the current node has been rebalanced
        {
            if (!isStackEmpty())
            {
                // If the stack is not empty, get the grandparent
                struct node *grandParent = peek();
                if (grandParent->left == curr)
                {
                    grandParent->left = rebalanced;
                }
                else
                {
                    grandParent->right = rebalanced;
                }
            }
            else
            {
                root = rebalanced;
            }
        }
    }

    printf("Node inserted successfully\n");
}

struct node *Search(int data)
{
    struct node *temp;
    temp = root;

    while (temp != NULL)
    {
        if (data == temp->data)
        {
            return temp;
        }

        if (data < temp->data)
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

    while (curr != NULL || !isStackEmpty())
    {
        while (curr != NULL)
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

    if (root == NULL)
    {
        return;
    }

    push(root);

    while (!isStackEmpty())
    {
        curr = pop();
        printf("%d ", curr->data);

        if (curr->right != NULL)
        {
            push(curr->right);
        }

        if (curr->left != NULL)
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

    while (curr != NULL || !isStackEmpty())
    {
        if (curr != NULL)
        {
            push(curr);
            curr = curr->left;
        }
        else
        {
            peekNode = top->treeNode;

            if (peekNode->right != NULL && lastVisited != peekNode->right)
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
    if (root == NULL)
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
    // Function to delete a node from the AVL tree
    struct node *curr;// Pointer to the current node being processed during deletion
    struct node *parent;// Pointer to keep track of the parent node
    struct node *succParent;// Pointer to keep track of the parent of the successor node
    struct node *succ;// Pointer to the successor node (the node that will replace the deleted node)
    struct node *child;// Pointer to the child of the node being deleted (if any)
    struct node *rebalanced;// Pointer to the node that has been rebalanced after deletion
    struct node *grandParent;// Pointer to the grandparent of the current node being processed during rebalancing
    int bf;

    curr = root;
    parent = NULL;

    if (root == NULL)
    {
        printf("Tree is empty\n");
        return;
    }

    while (curr != NULL && curr->data != data)
    {
        parent = curr;
        push(parent);

        if (data < curr->data)
        {
            curr = curr->left;
        }
        else
        {
            curr = curr->right;
        }
    }

    if (curr == NULL)
    {
        printf("Node not found in tree.\n");
        while (!isStackEmpty())
        {
            pop();
        }
        return;
    }

    if (curr->left != NULL && curr->right != NULL)
    {
        succParent = curr; 
        succ = curr->right;
        push(succParent);

        while (succ->left != NULL)
        {
            succParent = succ;
            push(succParent);
            succ = succ->left;
        }

        curr->data = succ->data;
        curr = succ;
        parent = succParent;
    }

    if (curr->left != NULL)
    {
        child = curr->left;
    }
    else
    {
        child = curr->right;
    }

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

    while (!isStackEmpty())
    {
        curr = pop();
        updateHeight(curr);
        bf = getBalanceFactor(curr);
        rebalanced = curr;

        if (bf > 1)
        {
            if (getBalanceFactor(curr->left) >= 0)
            {
                rebalanced = rightRotate(curr);
            }
            else
            {
                curr->left = leftRotate(curr->left);
                rebalanced = rightRotate(curr);
            }
        }
        else if (bf < -1)
        {
            if (getBalanceFactor(curr->right) <= 0)
            {
                rebalanced = leftRotate(curr);
            }
            else
            {
                curr->right = rightRotate(curr->right);
                rebalanced = leftRotate(curr);
            }
        }

        if (rebalanced != curr)
        {
            if (!isStackEmpty())
            {
                grandParent = peek();
                if (grandParent->left == curr)
                {
                    grandParent->left = rebalanced;
                }
                else
                {
                    grandParent->right = rebalanced;
                }
            }
            else
            {
                root = rebalanced;
            }
        }
    }

    printf("Node deleted successfully\n");
}

int getValidInteger(int *value)
{
    if (scanf("%d", value) != 1)
    {
        printf("Invalid input! Please enter an integer value.\n");
        while (getchar() != '\n');
        return 0;
    }
    return 1;
}

void UpdateNode(int oldData)
{
    int newData;
    struct node *temp;

    temp = Search(oldData);

    if (temp == NULL)
    {
        printf("Node to update not found.\n");
        return;
    }

    printf("Enter new value: ");

    if (!getValidInteger(&newData))
    {
        return;
    }

    if (Search(newData) != NULL)
    {
        printf("Duplicate values not allowed in AVL tree!\n");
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

        if (!getValidInteger(&choice))
        {
            continue;
        }

        switch (choice)
        {
            case 1:
                printf("Enter data to insert: ");
                if (getValidInteger(&data))
                {
                    Insert(data);
                }
                break;

            case 2:
                readTree();
                break;

            case 3:
                printf("Enter data to update: ");
                if (getValidInteger(&data))
                {
                    UpdateNode(data);
                }
                break;

            case 4:
                printf("Enter data to delete: ");
                if (getValidInteger(&data))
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

    } while (choice != 5);

    return 0;
}