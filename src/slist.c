#include <collections/slist.h>

#include <assert.h>

void slist_init(SList *list) {
    assert(list != nullptr);
    *list = (SList){};
}

bool slist_is_empty(const SList *list) {
    assert(list != nullptr);
    return list->head == nullptr;
}

bool slist_contains(const SList *list, const SListNode *node) {
    assert(list != nullptr);
    for (const SListNode *it = list->head; it != nullptr; it = it->next) {
        if (it == node) {
            return true;
        }
    }
    return false;
}

void slist_push_front(SList *list, SListNode *node) {
    assert(list != nullptr);
    assert(node != nullptr);
    assert(!slist_contains(list, node));
    node->next = list->head;
    list->head = node;
    list->len++;
}

SListNode *slist_pop_front(SList *list) {
    assert(list != nullptr);
    SListNode *node = list->head;
    if (node == nullptr) {
        return nullptr;
    }
    list->head = node->next;
    node->next = nullptr;
    list->len--;
    return node;
}

void slist_insert_after(SList *list, SListNode *pos, SListNode *node) {
    assert(list != nullptr);
    assert(pos != nullptr && node != nullptr);
    assert(slist_contains(list, pos));
    assert(!slist_contains(list, node));
    node->next = pos->next;
    pos->next = node;
    list->len++;
}

SListNode *slist_remove_after(SList *list, SListNode *pos) {
    assert(list != nullptr);
    assert(pos != nullptr);
    assert(slist_contains(list,pos));
    SListNode *node = pos->next;
    if (node == nullptr) {
        return nullptr;
    }
    pos->next = node->next;
    node->next = nullptr;
    list->len--;
    return node;
}

bool slist_remove(SList *list, SListNode *node) {
    assert(list != nullptr);
    assert(node != nullptr);
    SListNode **link = &list->head;
    while (*link != nullptr && *link != node) {
        link = &(*link)->next;
    }
    if (*link == nullptr) {
        return false;
    }
    *link = node->next;
    node->next = nullptr;
    list->len--;
    return true;
}

void slist_reverse(SList *list) {
    assert(list != nullptr);
    SListNode *prev = nullptr;
    SListNode *cur = list->head;
    while (cur != nullptr) {
        SListNode *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    list->head = prev;
}
