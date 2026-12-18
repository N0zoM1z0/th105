#include "SpellData.hpp"

#include <new>

namespace th105 {

void SpellTree::destroy_subtree(SpellTreeNode *node)
{
    SpellTreeNode *current = node;
    while (!current->is_nil) {
        destroy_subtree(current->right);
        SpellTreeNode *next = current->left;
        current->value_10.description.~String28();
        current->value_10.name_00.~String28();
        ::operator delete(current);
        current = next;
    }
}

} // namespace th105
