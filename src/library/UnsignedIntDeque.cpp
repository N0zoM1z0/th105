#include <deque>

// Compiler-library context, excluded from authored progress. The UDP senders
// call this out of line; compile without /GL so LTCG cannot inline it.
template void std::deque<unsigned int>::push_back(const unsigned int &);
