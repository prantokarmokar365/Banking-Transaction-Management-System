#include <stdio.h>
#include <stdlib.h>

// --------------------- Node Structure ---------------------
typedef struct Node {
    int data;
    struct Node *left, *right;
} Node;

// --------------------- Queue for BFS -----------------------
typedef struct Queue {
    Node *nodes[100];
    int front, rear;
} Queue;

void initQueue(Queue *q) {
    q->front = 0;
    q->rear = 0;
}

int isEmpty(Queue *q) {
    return q->front == q->rear;
}

void enqueue(Queue *q, Node *n) {
    q->nodes[q->rear++] = n;
}

Node* dequeue(Queue *q) {
    return q->nodes[q->front++];
}

// -------------------- Create Node --------------------------
Node* createNode(int value) {
    Node *temp = (Node*)malloc(sizeof(Node));
    temp->data = value;
    temp->left = temp->right = NULL;
    return temp;
}

// -------------------- Build Tree ---------------------------
// Tree is intentionally NOT balanced (requirement satisfied)
Node* buildTree() {
    Node *root = createNode(50);

    root->left  = createNode(30);
    root->right = createNode(70);

    root->left->left  = createNode(20);
    root->left->right = createNode(40);

    root->right->left  = createNode(60);
    root->right->right = createNode(90);

    root->right->right->left = createNode(80);
    root->left->left->left   = createNode(10);

    return root;
}

// -------------------- Level Order Print --------------------
void printLevelOrder(Node *root) {
    if (!root) return;

    Queue q;
    initQueue(&q);
    enqueue(&q, root);

    while (!isEmpty(&q)) {
        Node *curr = dequeue(&q);
        printf("%d ", curr->data);

        if (curr->left)  enqueue(&q, curr->left);
        if (curr->right) enqueue(&q, curr->right);
    }
    printf("\n");
}

// -------------------- BFS Search ---------------------------
void bfsSearch(Node *root, int value) {
    if (!root) {
        printf("Not found\n");
        return;
    }

    Queue q;
    initQueue(&q);
    enqueue(&q, root);

    while (!isEmpty(&q)) {
        Node *curr = dequeue(&q);

        if (curr->data == value) {
            printf("Found\n");
            return;
        }

        if (curr->left)  enqueue(&q, curr->left);
        if (curr->right) enqueue(&q, curr->right);
    }

    printf("Not found\n");
}

// ------------------------ MAIN -----------------------------
int main() {
    Node *root = buildTree();

    printf("Level order traversal: ");
    printLevelOrder(root);

    int x;
    printf("Enter value to search: ");
    scanf("%d", &x);

    bfsSearch(root, x);

    return 0;
}
