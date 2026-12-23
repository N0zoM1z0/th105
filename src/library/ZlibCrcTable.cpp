// zlib 1.2.3's CRC table (no DYNAMIC_CRC_TABLE).
#include "../../third_party/zlib-1.2.3/zutil.h"
#define TBLS 8
#include "../../third_party/zlib-1.2.3/crc32.h"
#include "library/ZlibCrcTable.hpp"
extern "C" const unsigned long FAR *ZEXPORT get_crc_table(void)
{
    return (const unsigned long FAR *)crc_table;
}
