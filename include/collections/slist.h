#ifndef COLLECTIONS_SLIST_H
#define COLLECTIONS_SLIST_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SListNode {
    struct SListNode *next;
} SListNode;

typedef struct SList {
    SListNode *head;
    size_t len;
} SList;

COLLECTIONS_API void slist_init(SList *list);
[[nodiscard]] COLLECTIONS_API bool slist_is_empty(const SList *list);
[[nodiscard]] COLLECTIONS_API bool slist_contains(const SList *list, const SListNode *node);
COLLECTIONS_API void slist_push_front(SList *list, SListNode *node);
[[nodiscard]] COLLECTIONS_API SListNode *slist_pop_front(SList *list);
COLLECTIONS_API void slist_insert_after(SList *list, SListNode *pos, SListNode *node);
[[nodiscard]] COLLECTIONS_API SListNode *slist_remove_after(SList *list, SListNode *pos);
[[nodiscard]] COLLECTIONS_API bool slist_remove(SList *list, SListNode *node);
COLLECTIONS_API void slist_reverse(SList *list);

#define slist_for_each(it, list) for (SListNode *(it) = (list)->head; (it) != nullptr; (it) = (it)->next)

#ifdef __cplusplus
}
#endif

#endif
