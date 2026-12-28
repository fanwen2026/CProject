#ifndef CPROJECT_LINKED_LIST_H
#define CPROJECT_LINKED_LIST_H

typedef struct ListNode {
    int value;
    struct ListNode *next;
} ListNode;

/*
 * Reverses a singly linked list in place and returns its new head.
 * Returns NULL when head is NULL.
 */
ListNode *reverse_list(ListNode *head);

#endif /* CPROJECT_LINKED_LIST_H */
