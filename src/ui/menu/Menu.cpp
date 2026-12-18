#include "ui/menu/Menu.hpp"

namespace th105 {

// The second slot of the base vtable at 0x006C196C is the shared return
// at 0x0041F890. Concrete menus may reset their selection here.
void Menu::unknown_menu_method()
{
}

} // namespace th105
