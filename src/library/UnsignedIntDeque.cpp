#include <deque>

// The UDP senders call this out of line.
template void std::deque<unsigned int>::push_back(const unsigned int &);
