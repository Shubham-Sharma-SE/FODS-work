// CRUD Operations On Binary Search Tree With Iterative Implementation//
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
struct node
{
    int data;
    struct node *left;
    struct node *right;
};
struct queue
{
    struct node *data;
    struct queue *next;
};
struct stack
{
    struct node *data;
    struct stack *next;
};


struct node *root = NULL;
struct node *front = NULL;
struct node *rear = NULL;
struct node *top = NULL;

struct node *createNode()
{
    struct node *newnode;
    newnode = (struct node *)malloc(sizeof(struct node));
    printf("Enter data:");
    scanf("%d", &newnode->data);
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}
UpdateNode(int data){
    struct node *temp = root;
    


}
int Insert(int data)
{
    struct node *newnode = createNode();
    if (root == NULL)
    {
        root = newnode; // *if the tree is empty then the new node will be the root node*//
        printf("Node inserted successfully\n");        
        return 1;
    }
    
    struct node *temp = root;
    struct node *parent = NULL;
    while (temp != NULL)
    {
        parent = temp;
        if (data < temp->data)
            temp = temp->left;
        else
            temp = temp->right;
    }
    if (data < parent->data)
        parent->left = newnode;
    else
        parent->right = newnode;
    return 1;

}
/*inorder traversal- left-root-right
   preoder traversal- root-left-right
   postorder traversal- left-right-root*/
void preorderIterative()
{
    struct node *node = root;
    struct node *previous = NULL;

    while (node != NULL || top != NULL)
    {
        while (node != NULL)
        {
            push(node);
            node = node->left;
        }

        node = top->data;
        pop();

        printf("%d ", node->data);

        node = node->right;
    }
    printf("\n");

}
void preorderIterative()
{
    struct node *node = root;
    struct node *previous = NULL;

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
            printf("%d ", node->data);
            previous = node;
            pop();
            node = NULL;
        }
    }
    printf("\n");
}
voidinorderIterative()
{
    struct node *node = root;
    struct node *previous = NULL;

    while (node != NULL || top != NULL)
    {
        while (node != NULL)
        {
            push(node);
            node = node->left;
        }

        node = top->data;
        pop();

        printf("%d ", node->data);

        node = node->right;
    }
    printf("\n");
}
void readTree(){
printf("\nInorder Iterative: ");
    inorderIterative();

    printf("Preorder Iterative: ");
    preorderIterative();

    printf("Postorder Iterative: ");
    postorderIterative();
}
void DeleteNode(int data)
{
    struct node *temp = root;
    struct node *parent = NULL;
    struct node *searchNode = NULL;
    struct node *deleteNode = NULL;
    struct node *deleteParent = NULL;
    struct node *successor = NULL;
    bool found = false;
    searchNode = root;
    while (searchNode != NULL)
    {
        if (data == searchNode->data)
        {
            found = true;
            break;
        }
        else if (data < searchNode->data)
        {
            parent = searchNode;
            searchNode = searchNode->left;
        }
        else
        {
            parent = searchNode;
            searchNode = searchNode->right;
        }
    }
    if (root == NULL)
    {
        printf("Tree is empty\n");
        return;
    }
    if (searchNode->left != NULL)
    {
        // rightmost node of the LeftSubtree
        deleteNode = searchNode->left;
        deleteParent = searchNode;
        while (deleteNode->right != NULL)
        {
            deleteParent = deleteNode;
            deleteNode = deleteNode->right;
        }
    }
    else
    {
        // Leftmost node of the RightSubtree
        deleteNode = searchNode->right;
        deleteParent = searchNode;
        while (deleteNode->right != NULL)
        {
            deleteNode = deleteNode->left;
        }
        if (deleteNode->left != NULL && deleteNode->right != NULL)
        {
            if (deleteParent->left == deleteNode)
            {
                deleteParent->left = deleteNode->left;
            }
            else
            {
                deleteParent->right = deleteNode->left;
            }
        }
        else if (deleteNode->left == NULL && deleteNode->right != NULL)
        {
            if (deleteParent->left == deleteNode)
            {
                deleteParent->left = deleteNode->right;
            }
            else
            {
                deleteParent->right = deleteNode->right;
            }
        }
        else if (deleteNode->left != NULL && deleteNode->right == NULL)
        {
            if (deleteParent->left == deleteNode)
            {
                deleteParent->left = deleteNode->left;
            }
            else
            {
                deleteParent->right = deleteNode->left;
            }
        }
        else
        {
            if (deleteParent->left == deleteNode)
            {
                deleteParent->left = NULL;
            }
            else
            {
                deleteParent->right = NULL;
            }
        }
        searchNode->data = deleteNode->data;
        free(deleteNode);
        printf("Node deleted successfully\n");
    }
}

int main()
{
    int choice, data;
    printf("1.Create\n");
    printf("2.Read\n");
    printf("3.Update\n");
    printf("4.Delete\n");
    printf("5.Exit\n");
    printf("Enter your choice:");
    if (scanf("%d", &choice) != 1)
    {
        printf("Invalid input. Please enter a number.\n");
        while (getchar() != '\n')
            ;
    }
    while (choice != 5)
    {

        switch (choice)
        {

        case 1:
            printf("Enter data to insert:");
            scanf("%d", &data);
            Insert(data);
            break;
        case 2:
           readTree();
            break;   
        case 3:
            printf("Enter data to update:");
            scanf("%d", &data);
            UpdateNode(data);
            break;
        case 4:
            printf("Enter data to delete:");
            scanf("%d", &data);
            DeleteNode(data);
            break;
        default:
             printf("Invalid choice\n");
                break;    
        }
    }
}
