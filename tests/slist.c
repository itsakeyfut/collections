#include <cuno/test.h>

#include <collections/container_of.h>
#include <collections/slist.h>

typedef struct Item {
    int value;
    SListNode node;
} Item;

static int value_of(const SListNode *node) { return container_of(node, const Item, node)->value; }

static void check_values(const SList *list, const int *expected, size_t n) {
    cuno_require_eq(list->len, n);
    const SListNode *it = list->head;
    for (size_t i = 0; i < n; i++) {
        cuno_require_ne(it, nullptr);
        cuno_check_eq(value_of(it), expected[i]);
        it = it->next;
    }
    cuno_check_eq(it, nullptr);
}

#define CHECK_VALUES(list, ...)                                                                    \
    check_values((list), (const int[]){__VA_ARGS__},                                               \
                 sizeof((const int[]){__VA_ARGS__}) / sizeof(int))

static void push_all(SList *list, Item *items, size_t n) {
    for (size_t i = n; i > 0; i--) {
        slist_push_front(list, &items[i - 1].node);
    }
}

cuno_test("init makes an empty list") {
    SList list;
    slist_init(&list);
    cuno_check(slist_is_empty(&list));
    cuno_check_eq(list.len, 0);
    cuno_check_eq(slist_pop_front(&list), nullptr);
}

cuno_test("push front puts the newest node first") {
    Item a = {.value = 1};
    Item b = {.value = 2};
    Item c = {.value = 3};
    SList list;
    slist_init(&list);
    slist_push_front(&list, &a.node);
    slist_push_front(&list, &b.node);
    slist_push_front(&list, &c.node);
    CHECK_VALUES(&list, 3, 2, 1);
    cuno_check(!slist_is_empty(&list));
}

cuno_test("pop front returns nodes in reverse order of pushing") {
    Item items[3] = {{.value = 10}, {.value = 20}, {.value = 30}};
    SList list;
    slist_init(&list);
    push_all(&list, items, 3);

    SListNode *n = slist_pop_front(&list);
    cuno_require_ne(n, nullptr);
    cuno_check_eq(value_of(n), 10);
    cuno_check_eq(n->next, nullptr);
    CHECK_VALUES(&list, 20, 30);
}

cuno_test("contains finds only nodes in the list") {
    Item a = {.value = 1};
    Item b = {.value = 2};
    SList list;
    slist_init(&list);
    slist_push_front(&list, &a.node);
    cuno_check(slist_contains(&list, &a.node));
    cuno_check(!slist_contains(&list, &b.node));
}

cuno_test("one item can be in two lists through two nodes") {
    typedef struct Unit {
        int id;
        SListNode alive;
        SListNode selected;
    } Unit;

    Unit u1 = {.id = 1};
    Unit u2 = {.id = 2};
    SList alive;
    SList selected;
    slist_init(&alive);
    slist_init(&selected);
    slist_push_front(&alive, &u1.alive);
    slist_push_front(&alive, &u2.alive);
    slist_push_front(&selected, &u2.selected);

    cuno_check_eq(alive.len, 2);
    cuno_check_eq(selected.len, 1);
    cuno_check_eq(container_of(selected.head, Unit, selected)->id, 2);
}


cuno_test("insert after links a node behind the given one") {
    Item items[3] = { { .value = 1 }, { .value = 2 }, { .value = 3 } };
    Item x = { .value = 9 };
    SList list;
    slist_init(&list);
    push_all(&list, items, 3);

    slist_insert_after(&list, &items[0].node, &x.node);
    CHECK_VALUES(&list, 1, 9, 2, 3);

    Item y = { .value = 8 };
    slist_insert_after(&list, &items[2].node, &y.node);
    CHECK_VALUES(&list, 1, 9, 2, 3, 8);
}

cuno_test("remove after unlinks the following node") {
    Item items[3] = { { .value = 1 }, { .value = 2 }, { .value = 3 } };
    SList list;
    slist_init(&list);
    push_all(&list, items, 3);

    SListNode *removed = slist_remove_after(&list, &items[0].node);
    cuno_check_eq(removed, &items[1].node);
    cuno_check_eq(removed->next, nullptr);
    CHECK_VALUES(&list, 1, 3);
    cuno_check_eq(slist_remove_after(&list, &items[2].node), nullptr);
}

cuno_test("remove unlinks the head, a middle node, and the tail") {
    Item items[5] = { { .value = 1 }, { .value = 2 }, { .value = 3 }, { .value = 4 }, { .value = 5 } };
    SList list;
    slist_init(&list);
    push_all(&list, items, 5);

    cuno_check(slist_remove(&list, &items[0].node));
    CHECK_VALUES(&list, 2, 3, 4, 5);
    cuno_check(slist_remove(&list, &items[2].node));
    CHECK_VALUES(&list, 2, 4, 5);
    cuno_check(slist_remove(&list, &items[4].node));
    CHECK_VALUES(&list, 2, 4);
    cuno_check_eq(items[4].node.next, nullptr);
}

cuno_test("remove reports a node that is not in the list") {
    Item a = {.value = 1};
    Item outsider = {.value = 2};
    SList list;
    slist_init(&list);
    slist_push_front(&list, &a.node);
    cuno_check(!slist_remove(&list, &outsider.node));
    cuno_check_eq(list.len, 1);
}

cuno_test("reverse flips the order") {
    Item items[4] = { { .value = 1 }, { .value = 2 }, { .value = 3 }, { .value = 4 } };
    SList list;
    slist_init(&list);
    push_all(&list, items, 4);

    slist_reverse(&list);
    CHECK_VALUES(&list, 4, 3, 2, 1);
    slist_reverse(&list);
    CHECK_VALUES(&list, 1, 2, 3, 4);
}

cuno_test("reverse handles empty and single element lists") {
    SList list;
    slist_init(&list);
    slist_reverse(&list);
    cuno_check(slist_is_empty(&list));

    Item a = { .value = 7 };
    slist_push_front(&list, &a.node);
    slist_reverse(&list);
    CHECK_VALUES(&list, 7);
}
