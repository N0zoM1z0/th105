#pragma once

namespace th105 {

// Observed prefix only. The auxiliary words and concrete nested deque types
// remain deliberately opaque until their constructors and iterator ABI are
// reconstructed.
struct CsvReader {
    unsigned unknown_00;
    void *row_map;
    unsigned row_map_capacity;
    unsigned row_start;
    unsigned row_count;
    unsigned outer_iterator_aux;
    CsvReader *outer_iterator_owner;
    unsigned outer_row_position;
    unsigned inner_iterator_aux;
    void *current_row;
    unsigned current_field_position;
    unsigned char parser_comment;
    unsigned char parser_quote;

    CsvReader()
        : row_map(0), row_map_capacity(0), row_start(0), row_count(0),
          outer_iterator_aux(0), outer_iterator_owner(0), outer_row_position(0),
          inner_iterator_aux(0), current_row(0), current_field_position(0)
    {}

    bool load(const char *path);
    int next_int();
    void *next_string(void *out_string);
    bool advance_row();
    void clear_rows() throw();
    ~CsvReader() throw() { clear_rows(); }
};

} // namespace th105
