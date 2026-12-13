#pragma once

namespace th105 {

// Target ABI token: the 16-bit slot is valid only with its 16-bit generation.
struct ResourceHandleToken {
    unsigned short slot_00;
    unsigned short generation_02;
};

// The value stored in the stable slot table is an owning external-resource
// pointer.  0x00402680 publishes a zeroed cell before the bitmap/wave loader
// populates it; 0x00404FA0 releases and clears that same cell.
struct ResourceSlotCell {
    void *resource_00;
};

typedef char ResourceHandleToken_size_must_be_0x04[
    sizeof(ResourceHandleToken) == 0x04 ? 1 : -1];
typedef char ResourceSlotCell_size_must_be_0x04[
    sizeof(ResourceSlotCell) == 0x04 ? 1 : -1];

} // namespace th105
