#include <map>
#include <string>

// Stock VC8 instantiations for the narrow Boost collation name map.
typedef std::pair<const std::string, std::string> CollateNamePair;
typedef std::_Tree<std::_Tmap_traits<std::string, std::string,
    std::less<std::string>, std::allocator<CollateNamePair>, false> > CollateNameTree;

// Leave node destruction inline, but keep the pair's normal thiscall entry.
template __declspec(noinline) CollateNamePair::~pair();
template void CollateNameTree::_Erase(CollateNameTree::_Nodeptr);
template std::string::~basic_string();

// Instantiate the actual range entry with its iterator and tree helpers
// visible. Separating the helpers changes register allocation in the splice.
template CollateNameTree::iterator CollateNameTree::erase(
    CollateNameTree::iterator, CollateNameTree::iterator);
