#include "ProfileMenu.hpp"

extern "C" unsigned char *__cdecl _mbschr(
    const unsigned char *text, unsigned int ch);
extern "C" __declspec(dllimport) int __stdcall CopyFileA(
    const char *existing_path, const char *new_path, int fail_if_exists);
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char *path);
extern "C" __declspec(dllimport) int __stdcall MoveFileA(
    const char *old_path, const char *new_path);

extern "C" const char profile_directory_prefix[];
extern "C" const char profile_copy_stem_suffix[] = "_";
extern "C" const char profile_file_extension[] = ".dat";
extern "C" const char profile_copy_success_text[] = "\x83\x52\x83\x73\x81\x5b\x82\xb5\x82\xdc\x82\xb5\x82\xbd";
extern "C" const char profile_copy_failure_text[] = "\x83\x52\x83\x73\x81\x5b\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd";
extern "C" const char profile_delete_success_text[];
extern "C" const char profile_delete_failure_text[];
extern "C" const char profile_rename_success_text[] = "\x96\xbc\x91\x4f\x82\xf0\x95\xcf\x8d\x58\x82\xb5\x82\xdc\x82\xb5\x82\xbd";
extern "C" const char profile_rename_failure_text[] =
    "\x96\xbc\x91\x4f\x82\xcc\x95\xcf\x8d\x58\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82"
    "\xbd";
extern "C" const char profile_commit_failure_suffix[] = " \x82\xcc\x8d\xec\x90\xac\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd";
extern "C" const char profile_commit_success_suffix[] = " \x82\xf0\x8d\xec\x90\xac\x82\xb5\x82\xdc\x82\xb5\x82\xbd";

extern template __declspec(noinline) std::string &std::string::append(const char *, std::size_t);
extern template __declspec(noinline) std::string &std::string::assign(const char *, std::size_t);

extern template __declspec(noinline) std::string std::operator+(const std::string &, const char *);
extern template __declspec(noinline) std::string std::operator+(const char *, const std::string &);
extern template __declspec(noinline) std::string &std::string::assign(const std::string &, std::size_t, std::size_t);

namespace th105 {

bool CProfileMenu::commit_create()
{
    std::string message;

    if (_mbschr(
            reinterpret_cast<const unsigned char *>(entered_stem.c_str()), '/') ||
        _mbschr(
            reinterpret_cast<const unsigned char *>(entered_stem.c_str()), '\\')) {
        message.assign(std::operator+(
            entered_stem, profile_commit_failure_suffix));
        show_profile_result(message.c_str());
        return false;
    }

    PlayerSlotRecord new_profile;
    new_profile.initialize_defaults();

    if (new_profile.save_to_profile(requested_filename.c_str())) {
        message.assign(std::operator+(
            entered_stem, profile_commit_success_suffix));
        show_profile_result(message.c_str());
        initialize_profile_menu();
        return true;
    }

    message.assign(std::operator+(
        entered_stem, profile_commit_failure_suffix));
    show_profile_result(message.c_str());
    return false;
}

bool CProfileMenu::commit_copy()
{
    std::string source_path;
    std::string destination_path;
    std::string destination_stem;

    source_path.assign(std::operator+(
        profile_directory_prefix, selected_filename));

    destination_stem.assign(std::operator+(
        std::operator+(profile_directory_prefix, selected_stem),
        profile_copy_stem_suffix));

    destination_path.assign(std::operator+(
        destination_stem, profile_file_extension));

    while (!CopyFileA(source_path.c_str(), destination_path.c_str(), 1)) {
        if (destination_path.size() >= 0x104) {
            message_text.assign(profile_copy_failure_text, 20);
            show_profile_result(message_text.c_str());
            return false;
        }

        destination_stem.append(profile_copy_stem_suffix, 1);
        destination_path.assign(std::operator+(
            destination_stem, profile_file_extension));
    }

    message_text.assign(profile_copy_success_text, 14);
    show_profile_result(message_text.c_str());
    initialize_profile_menu();
    return true;
}

bool CProfileMenu::commit_delete()
{
    std::string path;
    path.assign(std::operator+(
        profile_directory_prefix, selected_filename));

    if (DeleteFileA(path.c_str())) {
        message_text.assign(profile_delete_success_text, 12);
        show_profile_result(message_text.c_str());
        initialize_profile_menu();
        return true;
    }

    message_text.assign(profile_delete_failure_text, 18);
    show_profile_result(message_text.c_str());
    return false;
}

signed char CProfileMenu::commit_profile_change()
{
    if (_mbschr(
            reinterpret_cast<const unsigned char *>(entered_stem.c_str()), '/') ||
        _mbschr(
            reinterpret_cast<const unsigned char *>(entered_stem.c_str()), '\\')) {
        message_text.assign(profile_rename_failure_text, 24);
        show_profile_result(message_text.c_str());
        return 0;
    }

    std::string new_path = std::operator+(
        profile_directory_prefix, requested_filename);
    std::string old_path = std::operator+(
        profile_directory_prefix, selected_filename);

    DeleteFileA(selected_filename.c_str());
    if (MoveFileA(old_path.c_str(), new_path.c_str())) {
        message_text.assign(profile_rename_success_text, 18);
        show_profile_result(message_text.c_str());
        initialize_profile_menu();
        return 1;
    }

    message_text.assign(profile_rename_failure_text, 24);
    show_profile_result(message_text.c_str());
    return 0;
}

} // namespace th105
