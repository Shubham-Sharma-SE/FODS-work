
#include <stdio.h>
#include <stdlib.h>
#define Max 100

char vertex_name[Max];
int graph[Max][Max] = {0};
int visited[Max] = {0};
int vertex_count = 0;
int edge_count = 0;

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

struct Stack *top = NULL;
struct Queue *front = NULL;
struct Queue *rear = NULL;

int getIndex(char name)
{
    int i;

    for(i = 0; i < vertex_count; i++)
    {
        if(vertex_name[i] == name)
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
    if(top == NULL)
        return -1;

    struct Stack *temp = top;
    int value = temp->data;

    top = top->next;
    free(temp);

    return value;
}

int isStackEmpty()
{
    return top == NULL;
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
    if(front == NULL)
        return -1;

    struct Queue *temp = front;
    int value = temp->data;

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

void resetVisited()
{
    int i;

    for(i = 0; i < vertex_count; i++)
        visited[i] = 0;
}

void createVertex(char name)
{
    if(vertex_count == Max)
    {
        printf("Maximum vertex limit reached.\n");
        return;
    }

    if(getIndex(name) != -1)
    {
        printf("Vertex already exists.\n");
        return;
    }

    vertex_name[vertex_count] = name;
    vertex_count++;

    printf("Vertex %c created successfully.\n", name);
}

void createEdge(char source, char destination)
{
    int u, v;

    u = getIndex(source);
    v = getIndex(destination);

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

    if(graph[u][v] == 1)
    {
        printf("Edge already exists.\n");
        return;
    }

    graph[u][v] = 1;
    graph[v][u] = 1;
    edge_count++;
    printf("Edge %c - %c created successfully.\n",
           source, destination);
}
void display_graph(){
    
    int i, j;
    printf("Graph adjacency matrix:\n");
    for(i = 0; i < vertex_count; i++)
    {
        for(j = 0; j < vertex_count; j++)
        {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

void deleteVertex()
{
    char name;
    int index, i, j;

    printf("Enter vertex to delete: ");
    scanf(" %c", &name);

    index = getIndex(name);

    if(index == -1)
    {
        printf("Vertex not found.\n");
        return;
    }

    for(i = index; i < vertex_count - 1; i++)
    {
        vertex_name[i] = vertex_name[i + 1];

        for(j = 0; j < vertex_count; j++)
            graph[i][j] = graph[i + 1][j];
    }

    for(j = index; j < vertex_count - 1; j++)
    {
        for(i = 0; i < vertex_count - 1; i++)
            graph[i][j] = graph[i][j + 1];
    }

    vertex_count--;

    for(i = 0; i <= vertex_count; i++)
    {
        graph[vertex_count][i] = 0;
        graph[i][vertex_count] = 0;
    }

    printf("Vertex deleted successfully.\n");
}

void DFS(char start)
{
    int index, current, i,count =0;

    index = getIndex(start);

    if(index == -1)
    {
        printf("Vertex not found.\n");
        return;
    }

    resetVisited();

    push(index);

    printf("DFS: ");

    while(!isStackEmpty())
    {
        current = pop();

        if(visited[current] == 0)
        {
            printf("%c ", vertex_name[current]);

            visited[current] = 1;

            for(i = 0; i < vertex_count; i++)
            {
                if(graph[current][i] == 1 && visited[i] == 0)
                    push(i);
            }
        }
    }

    printf("\n");
}

void BFS(char start)
{
    int index, current, i;

    index = getIndex(start);

    if(index == -1)
    {
        printf("Vertex not found.\n");
        return;
    }

    resetVisited();

    visited[index] = 1;

    enqueue(index);

    printf("BFS: ");

    while(!isQueueEmpty())
    {
        current = dequeue();

        printf("%c ", vertex_name[current]);

        for(i = 0; i < vertex_count; i++)
        {
            if(graph[current][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                enqueue(i);
            }
        }
    }

    printf("\n");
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
        printf("1. Create Vertex\n");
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
                edge_count = 0;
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
                if(edge_count==0){
                    printf("DFS is not possible");
                    break;
                }
                else{
                    printf("Enter starting vertex: ");
                    scanf(" %c", &start);
              
                    DFS(start);
                }
                break;

            case 5:
                if(edge_count==0){
                    printf("BFS is not possible");
                    break;
                }
                else{
                    printf("Enter starting vertex: ");
                    scanf(" %c", &start);
                    BFS(start);
                }
                break;
            case 6:
                display_graph();
                break; 
            case 7:
                printf("Exiting program.\n");
                break;    
                
            default:
                printf("Invalid choice.\n");
        }

    } while(choice != 7);

    return 0;
}
