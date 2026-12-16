#include "CollisionList.hpp"

#include <new>

namespace th105 {

CollisionListNode *CollisionList::buy_sentinel()
{
    CollisionListNode *node = new CollisionListNode;
    node->next = node;
    node->previous = node;
    return node;
}

CollisionList::~CollisionList() throw()
{
    CollisionListNode *node = sentinel->next;
    sentinel->next = sentinel;
    sentinel->previous = sentinel;
    count = 0;
    while (node != sentinel) {
        CollisionListNode *next = node->next;
        delete node;
        node = next;
    }
    delete sentinel;
    sentinel = 0;
}

void * __cdecl create_collision_list_sentinel()
{
    CollisionListNode *node =
        static_cast<CollisionListNode *>(::operator new(sizeof(CollisionListNode)));
    if (node != 0) {
        node->next = node;
    }
    if (&node->previous != 0) {
        node->previous = node;
    }
    return node;
}

CollisionListNode * __stdcall create_collision_list_node(
    CollisionListNode *next,
    CollisionListNode *previous,
    void **payload)
{
    CollisionListNode *node =
        static_cast<CollisionListNode *>(::operator new(sizeof(CollisionListNode)));
    if (node != 0) {
        node->next = next;
    }
    if (&node->previous != 0) {
        node->previous = previous;
    }
    if (&node->payload != 0) {
        node->payload = *payload;
    }
    return node;
}

} // namespace th105
