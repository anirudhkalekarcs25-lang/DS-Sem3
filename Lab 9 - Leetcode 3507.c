#include <stdio.h>
#include <stdlib.h>

struct Node {
    int value;
    struct Node *next;
};

static struct Node *createNode(int value) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    if (!node) {
        return NULL;
    }
    node->value = value;
    node->next = NULL;
    return node;
}

static struct Node *buildList(const int *nums, int numsSize) {
    if (numsSize <= 0) {
        return NULL;
    }
    struct Node *head = createNode(nums[0]);
    struct Node *curr = head;
    for (int i = 1; i < numsSize; i++) {
        curr->next = createNode(nums[i]);
        curr = curr->next;
    }
    return head;
}

static void printList(const struct Node *head) {
    const struct Node *curr = head;
    while (curr != NULL) {
        printf("%d", curr->value);
        if (curr->next != NULL) {
            printf(" ");
        }
        curr = curr->next;
    }
    printf("\n");
}

static void freeList(struct Node *head) {
    while (head != NULL) {
        struct Node *next = head->next;
        free(head);
        head = next;
    }
}

// Returns 1 if any adjacent pair violates non-decreasing order, 0 if sorted
static int check(struct Node **head) {
    if (head == NULL || *head == NULL) {
        return 0;
    }
    struct Node *temp = *head;
    while (temp->next != NULL) {
        if (temp->value > temp->next->value) {
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

static int compare(struct Node **head) {
    if (head == NULL || *head == NULL || (*head)->next == NULL) {
        return 0;
    }

    int ops = 0;
    while (check(head) == 1) {
        struct Node *min = *head;
        int minSum = (*head)->value + (*head)->next->value;
        struct Node *temp = (*head)->next;

        while (temp != NULL && temp->next != NULL) {
            int pairSum = temp->value + temp->next->value;
            // Strictly '<' keeps the leftmost pair on ties
            if (pairSum < minSum) {
                minSum = pairSum;
                min = temp;
            }
            temp = temp->next;
        }

        struct Node *toDelete = min->next;
        min->value = min->value + toDelete->value;
        min->next = toDelete->next;
        free(toDelete);
        ops++;
    }

    return ops;
}

int main(void) {
    int n;
    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Final list: (empty)\n");
        printf("Number of operations: 0\n");
        return 0;
    }

    int *nums = (int *)malloc((size_t)n * sizeof(int));
    if (!nums) {
        return 1;
    }

    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &nums[i]) != 1) {
            free(nums);
            return 1;
        }
    }

    struct Node *head = buildList(nums, n);
    free(nums);

    int ops = compare(&head);

    printf("Final list: ");
    printList(head);
    printf("Number of operations: %d\n", ops);

    freeList(head);
    return 0;
}
