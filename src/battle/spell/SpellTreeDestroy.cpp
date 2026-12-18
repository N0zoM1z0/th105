#include "SpellData.hpp"

#include <new>

namespace th105 {

void SpellTree::destroy_subtree(SpellTreeNode *node)
{
    SpellTreeNode *current = node;
    while (!current->is_nil) {
        destroy_subtree(current->right);
        SpellTreeNode *next = current->left;
        current->value_10.description.~std::string();
        current->value_10.name_00.~std::string();
        ::operator delete(current);
        current = next;
    }
}

} // namespace th105
