#include "linked_list.h"

#include <stdio.h>

static int failures = 0;

#define CHECK(cond)                                                                                \
    do {                                                                                           \
        if (!(cond)) {                                                                             \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);                        \
            failures++;                                                                            \
        }                                                                                          \
    } while (0)

static void test_reverse_empty_list(void)
{
    CHECK(reverse_list(NULL) == NULL);
}

static void test_reverse_single_node_list(void)
{
    ListNode node = { .value = 7, .next = NULL };
    ListNode *head = reverse_list(&node);

    CHECK(head == &node);
    CHECK(head->next == NULL);
}

static void test_reverse_multiple_nodes(void)
{
    ListNode first = { .value = 1, .next = NULL };
    ListNode second = { .value = 2, .next = NULL };
    ListNode third = { .value = 3, .next = NULL };
    ListNode *head;

    first.next = &second;
    second.next = &third;
    head = reverse_list(&first);

    CHECK(head == &third);
    CHECK(head->value == 3);
    CHECK(head->next == &second);
    CHECK(head->next->value == 2);
    CHECK(head->next->next == &first);
    CHECK(head->next->next->value == 1);
    CHECK(head->next->next->next == NULL);
}

int main(void)
{
    test_reverse_empty_list();
    test_reverse_single_node_list();
    test_reverse_multiple_nodes();

    if (failures != 0) {
        fprintf(stderr, "%d check(s) failed\n", failures);
        return 1;
    }

    puts("all checks passed");
    return 0;
}
