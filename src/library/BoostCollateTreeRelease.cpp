#include <map>
#include <string>

// VC8 instantiations for the Boost collation name map.
typedef std::pair<const std::string, std::string> CollateNamePair;
typedef std::_Tree<std::_Tmap_traits<std::string, std::string, std::less<std::string>,
                                     std::allocator<CollateNamePair>, false> >
    CollateNameTree;

// Leave node destruction inline, but keep the pair's normal thiscall entry.
template __declspec(noinline) CollateNamePair::~pair();
template void CollateNameTree::_Erase(CollateNameTree::_Nodeptr);
template std::string::~basic_string();

// The range erase, with its iterator and tree helpers.
template CollateNameTree::iterator CollateNameTree::erase(CollateNameTree::iterator,
                                                          CollateNameTree::iterator);
