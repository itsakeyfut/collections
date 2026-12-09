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
