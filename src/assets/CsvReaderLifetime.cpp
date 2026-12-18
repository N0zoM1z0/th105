namespace th105 {

struct CsvReaderLifetimeView {
    unsigned unknown_00;
    void *row_map;
    unsigned row_map_capacity;
    unsigned row_start;
    unsigned row_count;
    unsigned outer_iterator_aux;
    CsvReaderLifetimeView *outer_iterator_owner;
    unsigned outer_row_position;
    unsigned inner_iterator_aux;
    void *current_row;
    unsigned current_field_position;
    unsigned char parser_comment;
    unsigned char parser_quote;
    unsigned char reserved_2e[2];

    ~CsvReaderLifetimeView() throw();
    void clear_rows() throw();
};

CsvReaderLifetimeView::~CsvReaderLifetimeView() throw()
{
    clear_rows();
}

typedef char CsvReaderLifetimeView_size_must_be_0x30[
    sizeof(CsvReaderLifetimeView) == 0x30 ? 1 : -1];

} // namespace th105
