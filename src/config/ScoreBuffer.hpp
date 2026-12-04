#pragma once

#include <cstring>

namespace th105 {

struct ScoreBuffer {
    unsigned char *data;
    unsigned position;

    explicit ScoreBuffer(unsigned capacity) : position(0)
    {
        data = new unsigned char[capacity];
    }

    ~ScoreBuffer()
    {
        position = 0;
        delete[] data;
    }

    unsigned read_u32()
    {
        unsigned value;
        std::memcpy(&value, data + position, sizeof(value));
        position += 4;
        return value;
    }

    void read(void *out, unsigned count)
    {
        std::memcpy(out, data + position, count);
        position += count;
    }

    void write_u32(unsigned value)
    {
        std::memcpy(data + position, &value, sizeof(value));
        position += 4;
    }

    void write(const void *in, unsigned count)
    {
        std::memcpy(data + position, in, count);
        position += count;
    }
};

typedef char ScoreBuffer_size[sizeof(ScoreBuffer) == 8 ? 1 : -1];

} // namespace th105
