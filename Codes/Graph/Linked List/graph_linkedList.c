
#include <stdio.h>
#include <stdlib.h>

#define Max 100

struct Node
{
    int data;
    struct Node *next;
};

struct Stack
{
    int data;
    struct Stack *next;
};

struct Queue
{
    int data;
    struct Queue *next;
};

char edge_countname[Max];
struct Node *adjacency[Max] = {NULL};
int edge_count[Max] = {0};
int visited[Max] = {0};
int edge_countcount = 0;

struct Stack *top = NULL;
struct Queue *front = NULL;
struct Queue *rear = NULL;

int getIndex(char name)
{
    int i;

    for(i = 0; i < edge_countcount; i++)
    {
        if(edge_countname[i] == name)
            return i;
    }

    return -1;
}

void push(int value)
{
    struct Stack *newNode = malloc(sizeof(struct Stack));

    if(newNode == NULL)
        return;

    newNode->data = value;
    newNode->next = top;
    top = newNode;
}

int pop()
{
    struct Stack *temp;
    int value;

    if(top == NULL)
        return -1;

    temp = top;
    value = temp->data;
    top = top->next;
    free(temp);

    return value;
}

int isStackEmpty()
{
    return top == NULL;
}

void clearStack()
{
    while(!isStackEmpty())
        pop();
}

void enqueue(int value)
{
    struct Queue *newNode = malloc(sizeof(struct Queue));

    if(newNode == NULL)
        return;

    newNode->data = value;
    newNode->next = NULL;

    if(front == NULL)
        front = rear = newNode;
    else
    {
        rear->next = newNode;
        rear = newNode;
    }
}

int dequeue()
{
    struct Queue *temp;
    int value;

    if(front == NULL)
        return -1;

    temp = front;
    value = temp->data;
    front = front->next;

    if(front == NULL)
        rear = NULL;

    free(temp);

    return value;
}

int isQueueEmpty()
{
    return front == NULL;
}

void clearQueue()
{
    while(!isQueueEmpty())
        dequeue();
}

void resetVisited()
{
    int i;

    for(i = 0; i < edge_countcount; i++)
        visited[i] = 0;
}

void addEdge(int source, int destination)
{
    struct Node *newNode = malloc(sizeof(struct Node));
    struct Node *temp;

    if(newNode == NULL)
        return;

    newNode->data = destination;
    newNode->next = NULL;

    if(adjacency[source] == NULL)
        adjacency[source] = newNode;
    else
    {
        temp = adjacency[source];

        while(temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }
}

int edgeExists(int source, int destination)
{
    struct Node *temp = adjacency[source];

    while(temp != NULL)
    {
        if(temp->data == destination)
            return 1;

        temp = temp->next;
    }

    return 0;
}

void createVertex(char name)
{
    if(edge_countcount == Max)
    {
        printf("Maximum vertex limit reached.\n");
        return;
    }

    if(getIndex(name) != -1)
    {
        printf("Vertex already exists.\n");
        return;
    }

    edge_countname[edge_countcount] = name;
    adjacency[edge_countcount] = NULL;
    edge_countcount++;

    printf("Vertex %c created successfully.\n", name);
}

void createEdge(char source, char destination)
{
    int u = getIndex(source);
    int v = getIndex(destination);

    if(u == -1 || v == -1)
    {
        printf("Invalid vertex.\n");
        return;
    }

    if(u == v)
    {
        printf("Self loops are not allowed.\n");
        return;
    }

    if(edgeExists(u, v))
    {
        printf("Edge already exists.\n");
        return;
    }

    addEdge(u, v);
    addEdge(v, u);

    edge_count[u]++;
    edge_count[v]++;

    printf("Edge %c - %c created successfully.\n",
           source, destination);
}

void freeList(struct Node *head)
{
    struct Node *temp;

    while(head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void deleteVertex()
{
    char name;
    int index, i;
    struct Node *temp;

    printf("Enter vertex to delete: ");
    scanf(" %c", &name);

    index = getIndex(name);

    if(index == -1)
    {
        printf("Vertex not found.\n");
        return;
    }

    edge_count[index];

    freeList(adjacency[index]);
    adjacency[index] = NULL;
    edge_count[index] = 0;

    for(i = 0; i < edge_countcount; i++)
    {
        struct Node *current = adjacency[i];
        struct Node *previous = NULL;

        while(current != NULL)
        {
            if(current->data == index)
            {
                if(previous == NULL)
                    adjacency[i] = current->next;
                else
                    previous->next = current->next;

                temp = current;
                current = current->next;
                free(temp);
                edge_count[i]--;
            }
            else
            {
                if(current->data > index)
                    current->data--;

                previous = current;
                current = current->next;
            }
        }
    }

    for(i = index; i < edge_countcount - 1; i++)
    {
        edge_countname[i] = edge_countname[i + 1];
        adjacency[i] = adjacency[i + 1];
        edge_count[i] = edge_count[i + 1];
    }

    edge_countcount--;

    adjacency[edge_countcount] = NULL;
    edge_count[edge_countcount] = 0;
    edge_countname[edge_countcount] = '\0';

    printf("Vertex deleted successfully.\n");
}

void displayGraph()
{
    int i;
    struct Node *temp;

    printf("\nGraph Adjacency List:\n");

    for(i = 0; i < edge_countcount; i++)
    {
        printf("%c --> ", edge_countname[i]);

        temp = adjacency[i];

        while(temp != NULL)
        {
            printf("%c --> ", edge_countname[temp->data]);
            temp = temp->next;
        }

        printf("NULL\n");
    }

}

void DFS(char start)
{
    int index = getIndex(start);
    int current;
    struct Node *temp;

    if(index == -1)
    {
        printf("Vertex not found.\n");
        return;
    }

    if(edge_count[index] == 0)
    {
        printf("DFS not possible. Starting vertex has no edges.\n");
        return;
    }

    resetVisited();
    clearStack();

    visited[index] = 1;
    push(index);

    printf("DFS: ");

    while(!isStackEmpty())
    {
        current = pop();

        printf("%c ", edge_countname[current]);

        temp = adjacency[current];

        while(temp != NULL)
        {
            if(visited[temp->data] == 0)
            {
                visited[temp->data] = 1;
                push(temp->data);
            }

            temp = temp->next;
        }
    }

    printf("\n");
}

void BFS(char start)
{
    int index = getIndex(start);
    int current;
    struct Node *temp;

    if(index == -1)
    {
        printf("Vertex not found.\n");
        return;
    }

    if(edge_count[index] == 0)
    {
        printf("BFS not possible. Starting vertex has no edges.\n");
        return;
    }

    resetVisited();
    clearQueue();

    visited[index] = 1;
    enqueue(index);

    printf("BFS: ");

    while(!isQueueEmpty())
    {
        current = dequeue();

        printf("%c ", edge_countname[current]);

        temp = adjacency[current];

        while(temp != NULL)
        {
            if(visited[temp->data] == 0)
            {
                visited[temp->data] = 1;
                enqueue(temp->data);
            }

            temp = temp->next;
        }
    }

    printf("\n");
}

void freeGraph()
{
    int i;

    for(i = 0; i < edge_countcount; i++)
        freeList(adjacency[i]);

    clearStack();
    clearQueue();
}

int main()
{
    int choice;
    char start, destination;

    createVertex('A');
    createVertex('B');
    createVertex('C');
    createVertex('D');

    createEdge('A', 'B');
    createEdge('A', 'C');
    createEdge('B', 'D');
    createEdge('C', 'D');

    do
    {
        printf("\n1. Create Vertex\n");
        printf("2. Create Edge\n");
        printf("3. Delete Vertex\n");
        printf("4. DFS\n");
        printf("5. BFS\n");
        printf("6. Display Graph\n");
        printf("7. Exit\n");

        printf("Enter choice: ");

        if(scanf("%d", &choice) != 1)
        {
            printf("Invalid input.\n");

            while(getchar() != '\n');

            continue;
        }

        switch(choice)
        {
            case 1:
                printf("Enter vertex name: ");
                scanf(" %c", &start);

                createVertex(start);
                break;

            case 2:
                printf("Enter source vertex: ");
                scanf(" %c", &start);

                printf("Enter destination vertex: ");
                scanf(" %c", &destination);

                createEdge(start, destination);
                break;

            case 3:
                deleteVertex();
                break;

            case 4:
                printf("Enter starting vertex: ");
                scanf(" %c", &start);

                DFS(start);
                break;

            case 5:
                printf("Enter starting vertex: ");
                scanf(" %c", &start);

                BFS(start);
                break;

            case 6:
                displayGraph();
                break;

            case 7:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while(choice != 7);

    freeGraph();

    return 0;
}
