#pragma once

// Win32 and Winsock values used by sources that declare the imports themselves.
// The names differ from the SDK macros so both can appear in one unit.
namespace th105 {

const unsigned long Win32Infinite = 0xFFFFFFFFu;
const unsigned long Win32StillActive = 259;
const int Win32ThreadPriorityTimeCritical = 15;

const unsigned long Win32GenericRead = 0x80000000u;
const unsigned long Win32GenericWrite = 0x40000000u;
const unsigned long Win32FileReadData = 0x0001;
const unsigned long Win32FileShareRead = 0x0001;
const unsigned long Win32CreateAlways = 2;
const unsigned long Win32OpenExisting = 3;
const unsigned long Win32FileAttributeNormal = 0x80;
const unsigned long Win32FileCurrent = 1; // SetFilePointer move method.

enum Win32SystemMetric {
    Win32ScreenWidth = 0,
    Win32ScreenHeight = 1,
    Win32CaptionHeight = 4,
    Win32BorderWidth = 5,
    Win32BorderHeight = 6,
    Win32DialogFrameWidth = 7,
    Win32DialogFrameHeight = 8,
    Win32EdgeWidth = 45,
    Win32EdgeHeight = 46
};

const int Win32InsertNotTopmost = -2;
const unsigned Win32SetPosNoSize = 0x0001;
const unsigned Win32SetPosFrameChanged = 0x0020;

const int WinsockVersion2 = 2;
const int WinsockInternetFamily = 2;
const int WinsockDatagramSocket = 2;

} // namespace th105
