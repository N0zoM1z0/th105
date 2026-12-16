#include <deque>
#include <string>

// Keep the parser's observed SDK call interfaces in native COFF.
extern template void std::deque<std::deque<std::string> >::_Tidy();
extern template std::string::iterator std::string::end();
extern template void std::deque<std::string>::push_back(const std::string &);
extern template std::string::iterator std::string::insert(std::string::iterator, char);
// Keep the string deque's map allocator at the native cdecl boundary.
extern template std::string **std::_Allocate(unsigned int, std::string **);

#include "library/PackageIndexTree.hpp"
extern template void PackageIndexTree::_Rrotate(PackageIndexTree::_Nodeptr);

#define TH105_PACKAGE_INDEX_CSV_LINK
#define TH105_USE_SOURCE_PNG_LIBRARIES
#include "assets/CsvFileLoading.cpp"
#include "battle/ScriptLifecycle.cpp"
#include <cstring>
#include <cstdlib>
#include <new>
namespace th105 {
void __stdcall parse_script_line(CScript *script, char *line)
{
    CCommandBase *command;
    char *colon = strchr(line, ':');
    if (colon != 0) {
        char *space = strchr(line, ' ');
        int length = (space != 0 && space < colon) ? space - line : colon - line;
        char *prefix = new char[length + 1];
        strncpy_s(prefix, length + 1, line, length);
        CScript::CommandMap::iterator found =
            script->commands_00.find(std::string(prefix));
        delete[] prefix;
        if (found != script->commands_00.end()) {
            command = found->second->create();
            command->parse(colon + 1);
            goto append;
        }
    }
    if (script->default_factory_0c == 0)
        return;
    command = script->default_factory_0c->create();
    command->parse(line);

append:
    script->pending_14.push_back(command);
}
}

bool CScript::load(const char *path, int option)
{
 th105::FileBufferContext file;
 if(!file.load_text(path))return false;
 clear_pending_commands();
 char delimiters[3]="\r\n";
 char *context;
 char *line=strtok_s(reinterpret_cast<char *>(file.data_00),delimiters,&context);
 while(line){
  if(*line!='#')th105::parse_script_line(this,line);
  line=strtok_s(0,delimiters,&context);
 }
 current_28=pending_14.begin();
 return true;
}

#ifndef TH105_TEXTURE_LOADER_ELSEWHERE
#include "assets/CBitmapDataRuntime.cpp"

#include "assets/PaletteFileDispatch.cpp"

#include "assets/BitmapTextureLoading.cpp"

// Loader and texture roots share these real reader/bitmap providers.
#include "ui/DesignBaseLoadLinked.cpp"
#endif

// The real loader and opener share the private package-index lookup.
#include "assets/PackageFileIndexRuntime.cpp"
#undef TH105_PACKAGE_INDEX_CSV_LINK
#include "engine/Mt19937.cpp"
#include "assets/PackageArchiveLoader.cpp"
