//Code To Implement Threaded Binary Tree
#include <stdio.h>
#include <stdlib.h>

 struct data
{
    int value;
    struct data *left;
    struct data *right;
    unsigned int leftThread; //inorder predecessor
    unsigned int rightThread;//inorder successor
};

struct data *root = NULL;

struct data *createNode(int val)
{
    struct data *node;
    node = (struct data *)malloc(sizeof(struct data));
    node->value = val;
    node->left = NULL;
    node->right = NULL;
    node->leftThread = 0;
    node->rightThread = 0;
    return node;
}

void Insert(int val)
{
    struct data *node;
    struct data *temp;
    int flaginserted; 

    node = createNode(val);

    if (root == NULL)
    {
        root = node;
        printf("Node inserted successfully\n");
        return;
    }

    temp = root;
    flaginserted = 0;

    while (!flaginserted)
    {
        if (temp->value > node->value)
        {
            if (temp->left == NULL)  //Left child is NULL, insert here
            {
                temp->left = node;
                node->right = temp;
                node->rightThread = 1;
                flaginserted = 1;
            }
            else
            {
                temp = temp->left;
            }
        }
        else if (temp->value < node->value)
        {
            if (temp->right == NULL || temp->rightThread == 1) 
            {
                node->right = temp->right;
                node->rightThread = temp->rightThread;
                temp->right = node;   
                temp->rightThread = 0;
                flaginserted = 1;
            }
            else
            {
                temp = temp->right;
            }
        }
        else
        {
            printf("Duplicate values not allowed in TBT!\n");
            free(node);
            return;
        }
    }

    printf("Node inserted successfully\n");
}

struct data *Search(int val)
{
    struct data *temp;
    temp = root;

    while (temp != NULL)
    {
        if (val == temp->value)
        {
            return temp;
        }

        if (val < temp->value)
        {
            temp = temp->left;
        }
        else
        {
            if (temp->rightThread == 1)
            {
                return NULL;
            }
            temp = temp->right;
        }
    }

    return NULL;
}

void inorder()
{
    struct data *temp;

    if (root == NULL)
    {
        return; 
    }
 
    temp = root;
    while (temp->left != NULL)  
    {
        temp = temp->left;
    }

    while (temp != NULL)
    {
        printf("%d ", temp->value);

        if (temp->rightThread == 1)
        {
            temp = temp->right;
        }
        else
        {
            temp = temp->right;
            if (temp != NULL)
            {
                while (temp->left != NULL) 
                {
                    temp = temp->left;
                }
            }
        }
    }

    printf("\n");
}

void preorder()
{
    struct data *temp;

    if (root == NULL)
    {
        return;
    }

    temp = root;

    while (temp != NULL)
    {
        printf("%d ", temp->value);

        if (temp->left != NULL)
        {
            temp = temp->left;
        }
        else if (temp->rightThread == 1)
        {
            while (temp != NULL && temp->rightThread == 1)
            {
                temp = temp->right;
            }
            if (temp != NULL)
            {
                temp = temp->right;
            }
        }
        else
        {
            temp = temp->right;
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
}

void DeleteNode(int val)
{
    struct data *curr; //node to be deleted
    struct data *parent; //inorder predecessor
    struct data *succ;   //inorder successor
    struct data *succParent; //inorder successor's parent
    struct data *child; //child of the node to be deleted
    struct data *temp; //temporary pointer

    curr = root;
    parent = NULL;

    if (root == NULL)
    {
        printf("Tree is empty\n");
        return;
    }

    while (curr != NULL)
    {
        if (val == curr->value) 
        {
            break;
        }

        parent = curr; 

        if (val < curr->value)
        {
            curr = curr->left;
        }
        else // val > curr->value
        {
            if (curr->rightThread == 1)  // If right is a thread, the node is not found
            {
                curr = NULL;
                break;
            }
            curr = curr->right;
        }
    }

    if (curr == NULL)
    {
        printf("Node not found in TBT.\n");
        return;
    }

    // If the node has two children, we need to find its inorder successor
    if (curr->left != NULL && curr->right != NULL && curr->rightThread == 0 ) // Node has two children
    { //threaded=0 actual child, threaded=1 means thread
        succParent = curr;
        succ = curr->right;

        while (succ->left != NULL) // Find the leftmost node in the right subtree
        {
            succParent = succ; //changing the succesor 
            succ = succ->left; //moving the succesor to left 
        }

        curr->value = succ->value; // Copy the value of the successor to the current node
        curr = succ;  // Now we need to delete the successor node 
        parent = succParent;
    }

    // Now delete the node
    if (curr->left != NULL)
    {
        child = curr->left;
    }
    else if (curr->rightThread == 0)
    {
        child = curr->right;
    }
    else
    {
        child = NULL;
    }

    if (parent == NULL)
    {
        root = child;
    }
    else if (parent->left == curr)
    {
        if (child != NULL)
        {
            parent->left = child;
            temp = child;
            while (temp->rightThread == 0 && temp->right != NULL)
            {
                temp = temp->right;
            }
            temp->right = curr->right;
        }
        else
        {
            parent->left = NULL;
        }
    }
    else
    {
        if (child != NULL)
        {
            parent->right = child;
        }
        else
        {
            parent->right = curr->right;
            parent->rightThread = 1;
        }
    }

    free(curr);
    printf("Node deleted successfully\n");
}

int getValidInteger(int *value)
{
    if (scanf("%d", value) != 1)
    {
        printf("Invalid input! Please enter an integer value.\n");
        while (getchar() != '\n');// Clears the rest of the characters
        return 0;
    }
    return 1;
}

void UpdateNode(int oldValue)
{
    int newValue;
    struct data *target;

    target = Search(oldValue);

    if (target == NULL)
    {
        printf("Node to update not found.\n");
        return;
    }

    printf("Enter new value: ");

    if (!getValidInteger(&newValue))
    {
        return;
    }

    if (Search(newValue) != NULL)
    {
        printf("Duplicate values not allowed in TBT!\n");
        return;
    }

    DeleteNode(oldValue);
    Insert(newValue);

    printf("Node updated successfully!\n");
}

int main()
{
    int choice;
    int dataValue;

    do
    {
        printf("\n1. Create\n");
        printf("2. Read \n");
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
                if (getValidInteger(&dataValue))
                {
                    Insert(dataValue);
                }
                break;

            case 2:
                readTree();
                break;

            case 3:
                printf("Enter value to update: ");
                if (getValidInteger(&dataValue))
                {
                    UpdateNode(dataValue);
                }
                break;

            case 4:
                printf("Enter value to delete: ");
                if (getValidInteger(&dataValue))
                {
                    DeleteNode(dataValue);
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
