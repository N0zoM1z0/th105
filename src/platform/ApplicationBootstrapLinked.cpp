// LTCG context for application bootstrap. The IME and gamepad initializers
// share the link so LTCG sees the eight-byte alignment the bootstrap root
// establishes; their frames keep that alignment.
#include "ApplicationBootstrap.cpp"
#include "ui/profile/ProfileImeWindow.cpp"
#include "input/DirectInputGamepadBootstrap.cpp"
