#include <list>

// Keep the SDK listener-list teardown as a separate CIL provider.
template void std::list<void *>::_Tidy();
