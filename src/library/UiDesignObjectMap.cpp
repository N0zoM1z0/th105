#include <map>

class CDesignObjectBase;

// VC8 tree instantiation behind the design object map.
typedef std::_Tree<
    std::_Tmap_traits<unsigned int, CDesignObjectBase *, std::less<unsigned int>,
                      std::allocator<std::pair<const unsigned int, CDesignObjectBase *> >, false> >
    DesignObjectTreeForAbi;

template DesignObjectTreeForAbi::iterator DesignObjectTreeForAbi::find(const unsigned int &);
