#include "InputCluster.hpp"

// Keep byte-vector growth in its own VC8 CIL input.
extern template std::vector<unsigned char>::iterator
std::vector<unsigned char>::insert(iterator, const unsigned char &);

#include "InputStateTableUpdate.cpp"
