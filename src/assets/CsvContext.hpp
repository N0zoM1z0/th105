#pragma once

#include <deque>
#include <string>
#include <stddef.h>

namespace th105 {

struct CsvContext {
    typedef std::deque<std::string> Row;
    typedef std::deque<Row> Rows;
    Rows rows;
    Rows::iterator row;
    Row::iterator field;
    bool comment, quote;

    bool load(const char *path);
    void parse(const char *text);
    void reset();
    void clear_rows() throw();
    int next_int();
    void next_string(std::string &out);
    bool advance_row();
};

typedef char CsvRowsSize[sizeof(CsvContext::Rows) == 0x14 ? 1 : -1];
typedef char CsvRowSize[sizeof(CsvContext::Row) == 0x14 ? 1 : -1];
typedef char CsvRowIteratorOffset[offsetof(CsvContext, row) == 0x14 ? 1 : -1];
typedef char CsvFieldIteratorOffset[offsetof(CsvContext, field) == 0x20 ? 1 : -1];
typedef char CsvFlagsOffset[offsetof(CsvContext, comment) == 0x2c ? 1 : -1];
typedef char CsvContextSize[sizeof(CsvContext) == 0x30 ? 1 : -1];

} // namespace th105
