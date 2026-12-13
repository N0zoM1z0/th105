#include "audio/WaveData.hpp"
#define TH105_FILE_READER_OWNER_DTOR_VISIBLE
#include "assets/FileReader.hpp"

#include <new>
#include <stddef.h>
#include <stdlib.h>

namespace th105 {

bool __stdcall load_cv3_wave_data(WaveData *output, const char *path)
{
    unsigned char **const data = &output->data_14;
    FileReaderOwner file;
    if (!file.open(path))
        return false;

    CFileReader *reader = file.reader;
    reader->read(&output->format_00, 18);
    unsigned int *const data_size = &output->data_size_18;
    reader->read(data_size, 4);
    if (*data_size != 0) {
        if (*data != 0) {
            delete[] *data;
            *data = 0;
        }
        unsigned char *const payload = new unsigned char[*data_size];
        const unsigned int bytes = *data_size;
        *data = payload;
        reader->read(payload, bytes);
    }
    return true;
}

struct RiffFileName {
    const char *text;
};

typedef char RiffFileNameSize[sizeof(RiffFileName) == 4 ? 1 : -1];

bool __cdecl load_wave_data(RiffFileName name, unsigned char *&payload,
    WaveFormatExStorage20 &format, unsigned int &payload_size)
{
    FileReaderOwner file;
    if (!file.open(name.text))
        return false;

    CFileReader *reader = file.reader;
    unsigned int riff_tag, wave_tag, format_tag, data_tag;
    reader->read(&riff_tag, 4);
    if (riff_tag != 0x46464952u)
        return false;

    unsigned int riff_size;
    reader->read(&riff_size, 4);
    reader->read(&wave_tag, 4);
    if (wave_tag != 0x45564157u)
        return false;

    reader->read(&format_tag, 4);
    if (format_tag != 0x20746D66u)
        return false;

    unsigned int format_size;
    reader->read(&format_size, 4);
    reader->read(&format, format_size);

    reader->read(&data_tag, 4);
    if (data_tag != 0x61746164u)
        return false;

    reader->read(&payload_size, 4);
    if (payload_size == 0)
        return false;

    if (payload != 0)
        delete[] payload;
    payload = new unsigned char[payload_size];
    const unsigned int bytes = payload_size;
    reader->read(payload, bytes);
    return true;
}

typedef char WaveFormatExStorage20Size[sizeof(WaveFormatExStorage20) == 0x14 ? 1 : -1];
typedef char WaveDataSize[sizeof(WaveData) == 0x1c ? 1 : -1];
typedef char WaveDataPayloadOffset[offsetof(WaveData, data_14) == 0x14 ? 1 : -1];
typedef char WaveDataSizeOffset[offsetof(WaveData, data_size_18) == 0x18 ? 1 : -1];

} // namespace th105
