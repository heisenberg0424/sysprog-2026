# include <stdio.h>
# include <stdlib.h>
# include <time.h>
# include <string.h>

struct list_node {
    int val;
    struct list_node *next;
};

struct list_node *fast_slow_middle_node(struct list_node *head)
{
    struct list_node *slow, *fast;
    slow = fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

struct list_node *single_pointer_middle_node(struct list_node *head)
{
    struct list_node *cur = head;
    int n = 0;
    while (cur) {
        ++n;
        cur = cur->next;
    }
    int k = 0;
    cur = head;
    while (k < n / 2) {
        ++k;
        cur = cur->next;
    }
    return cur;
}

struct list_node *create_list(int size) {
    struct list_node **list = malloc(sizeof(struct list_node*) * size);
    struct list_node *tmp;
    int target;

    for(int i=0;i<size;i++) {
        list[i] = malloc(sizeof(struct list_node));
        list[i]->next = NULL;
    }
    for(int i=size-1;i>0;i--) {
        target = rand()%i;
        tmp = list[i];
        list[i] = list[target];
        list[target] = tmp;
    }
    for(int i=0;i<size-1;i++) {
        list[i]->val = i;
        list[i]->next = list[i+1];
    }
    tmp = list[0];
    free(list);

    return tmp;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Enter link list size and method\n");
        return -1;
    }
    srand(time(NULL));
    int size = atoi(argv[1]);
    struct list_node *head = create_list(size);
    struct list_node *mid = NULL;
    if (!strcmp(argv[2], "fast_slow"))
        mid = fast_slow_middle_node(head);
    else if(!strcmp(argv[2], "single_pointer"))
        mid = single_pointer_middle_node(head);
    else
        printf("Unknown method.\n");
    printf("MID Node: %d\n", mid->val);
}
