#include "battle/spell/SpellData.hpp"
#include "assets/CsvContext.hpp"
#include "assets/TextFontOwner.hpp"
#include "ui/scene/Title.hpp"

extern template __declspec(noinline) std::string &std::string::assign(const char *, std::size_t);

namespace th105 {

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);
extern unsigned g_spell_texture_load_state;
extern unsigned g_spell_texture_upload_state;
extern TextFontOwner194 g_spell_composite_upload_state;

void SpellCardCsvLoader::parse_spell_csv_and_build_card_resources(
    const char *character_name,
    const char *path,
    SpellTextureHandles *image_owner,
    SpellRecordMap *records)
{
    CsvContext reader;
    reader.load(path);

    std::string composite_paths;
    int batch_count = 0;
    bool has_next_row;

    do {
        SpellCardRecord parsed;
        const int key = reader.next_int();
        reader.next_string(parsed.name_00);
        parsed.selector = static_cast<signed char>(reader.next_int());
        parsed.value_1e = static_cast<short>(reader.next_int());
        reader.next_string(parsed.description);
        parsed.value_3c = static_cast<short>(reader.next_int());
        parsed.value_3e = static_cast<short>(reader.next_int());

        SpellTextureHandles *handles = image_owner;
        if (handles != 0) {
            char card_path[260];
            wsprintfA(card_path, "data/card/%s/card%03d.bmp", character_name, key);

            unsigned card_handle;
            handles->push_back(*g_title_resource_manager.load_texture(
                &card_handle, card_path, &g_spell_texture_load_state,
                &g_spell_texture_upload_state));
            parsed.card_texture_handle = handles->back();
            composite_paths.append(parsed.name_00 + "<br>");
            parsed.value_48 = 16 * batch_count++;

            records->insert(std::pair<int, SpellCardRecord>(key, parsed));
            has_next_row = reader.advance_row();
            if (batch_count == 16 || !has_next_row) {
                TextureHandleResult composite_handle =
                    g_title_resource_manager.create_text_texture(
                        composite_paths.c_str(), &g_spell_composite_upload_state,
                        0x200, 0x100, 0, 0);
                handles->push_back(composite_handle.value);

                SpellRecordMap::reverse_iterator current = records->rbegin();
                for (int index = 0; index < batch_count; ++index)
                    (current++)->second.batch_texture_handle = composite_handle;

                composite_paths.assign("", 0u);
                batch_count = 0;
            }
        } else {
            records->insert(std::pair<int, SpellCardRecord>(key, parsed));
            has_next_row = reader.advance_row();
        }
    } while (has_next_row);
}

} // namespace th105
