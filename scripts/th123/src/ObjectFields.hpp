#pragma once

// Fields of an object that TH10.5 does not have. In th123 each start of an
// action sets them; without that a pooled object keeps what was there before.
inline void reset_new_fields(void *object)
{
    char *const bytes = static_cast<char *>(object);
    *reinterpret_cast<float *>(bytes + 0x198) = 1.0f; // its damage is multiplied by this
    *reinterpret_cast<short *>(bytes + 0x1A2) = 0;    // so many hits stagger one level more
}
