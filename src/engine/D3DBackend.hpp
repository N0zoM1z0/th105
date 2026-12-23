#pragma once

#include "CCriticalSection.hpp"

#include <list>
#include <stddef.h>

struct HWND__;

namespace th105 {

typedef long D3DHResult;
typedef ::HWND__ *D3DWindowHandle;

// The Direct3D9 COM methods the game calls, declared in vtable order so that
// ordinary virtual calls reach them.
struct D3DUnknown {
    virtual D3DHResult __stdcall QueryInterface(const void *, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct D3DSwapChain9 : D3DUnknown {
    virtual D3DHResult __stdcall Present(const void *source_rect, const void *destination_rect,
                                         D3DWindowHandle destination_window,
                                         const void *dirty_region,
                                         unsigned flags) = 0; // 3
};

struct D3DDeviceCaps;
struct D3DPresentParameters;

struct D3DDevice9 : D3DUnknown {
    virtual D3DHResult __stdcall TestCooperativeLevel() = 0;                          // 3
    virtual unsigned __stdcall GetAvailableTextureMem() = 0;                          // 4
    virtual D3DHResult __stdcall EvictManagedResources() = 0;                         // 5
    virtual D3DHResult __stdcall GetDirect3D(void **) = 0;                            // 6
    virtual D3DHResult __stdcall GetDeviceCaps(D3DDeviceCaps *) = 0;                  // 7
    virtual D3DHResult __stdcall GetDisplayMode(unsigned, void *) = 0;                // 8
    virtual D3DHResult __stdcall GetCreationParameters(void *) = 0;                   // 9
    virtual D3DHResult __stdcall SetCursorProperties(unsigned, unsigned, void *) = 0; // 10
    virtual void __stdcall SetCursorPosition(int, int, unsigned) = 0;                 // 11
    virtual int __stdcall ShowCursor(int) = 0;                                        // 12
    virtual D3DHResult __stdcall CreateAdditionalSwapChain(void *, void **) = 0;      // 13
    virtual D3DHResult __stdcall GetSwapChain(unsigned, D3DSwapChain9 **) = 0;        // 14
    virtual unsigned __stdcall GetNumberOfSwapChains() = 0;                           // 15
    virtual D3DHResult __stdcall Reset(D3DPresentParameters *) = 0;                   // 16
    virtual D3DHResult __stdcall Present(const void *, const void *, D3DWindowHandle,
                                         const void *) = 0; // 17
#define TH105_D3D_SLOT(N) virtual void __stdcall d3d_slot_##N() = 0;
    TH105_D3D_SLOT(18)
    TH105_D3D_SLOT(19)
    TH105_D3D_SLOT(20)
    TH105_D3D_SLOT(21)
    TH105_D3D_SLOT(22)
    TH105_D3D_SLOT(23)
    TH105_D3D_SLOT(24)
    TH105_D3D_SLOT(25)
    TH105_D3D_SLOT(26)
    TH105_D3D_SLOT(27)
    TH105_D3D_SLOT(28)
    TH105_D3D_SLOT(29)
    TH105_D3D_SLOT(30)
    TH105_D3D_SLOT(31)
    TH105_D3D_SLOT(32)
    TH105_D3D_SLOT(33)
    TH105_D3D_SLOT(34)
    TH105_D3D_SLOT(35)
    TH105_D3D_SLOT(36)
    TH105_D3D_SLOT(37)
    TH105_D3D_SLOT(38)
    TH105_D3D_SLOT(39)
    TH105_D3D_SLOT(40)
#undef TH105_D3D_SLOT
    virtual D3DHResult __stdcall BeginScene() = 0; // 41
    virtual D3DHResult __stdcall EndScene() = 0;   // 42
    virtual D3DHResult __stdcall Clear(unsigned, const void *, unsigned, unsigned, float,
                                       unsigned) = 0; // 43
#define TH105_D3D_SLOT(N) virtual void __stdcall d3d_slot_##N() = 0;
    TH105_D3D_SLOT(44)
    TH105_D3D_SLOT(45)
    TH105_D3D_SLOT(46)
    TH105_D3D_SLOT(47)
    TH105_D3D_SLOT(48)
    TH105_D3D_SLOT(49)
    TH105_D3D_SLOT(50)
    TH105_D3D_SLOT(51)
    TH105_D3D_SLOT(52)
    TH105_D3D_SLOT(53)
    TH105_D3D_SLOT(54)
    TH105_D3D_SLOT(55)
    TH105_D3D_SLOT(56)
#undef TH105_D3D_SLOT
    virtual D3DHResult __stdcall SetRenderState(unsigned, unsigned) = 0; // 57
#define TH105_D3D_SLOT(N) virtual void __stdcall d3d_slot_##N() = 0;
    TH105_D3D_SLOT(58)
    TH105_D3D_SLOT(59)
    TH105_D3D_SLOT(60)
    TH105_D3D_SLOT(61)
    TH105_D3D_SLOT(62)
    TH105_D3D_SLOT(63)
    TH105_D3D_SLOT(64)
#undef TH105_D3D_SLOT
    virtual D3DHResult __stdcall SetTexture(unsigned, void *) = 0; // 65
#define TH105_D3D_SLOT(N) virtual void __stdcall d3d_slot_##N() = 0;
    TH105_D3D_SLOT(66)
    virtual D3DHResult __stdcall SetTextureStageState(unsigned stage, unsigned type,
                                                      unsigned value) = 0; // 67
    TH105_D3D_SLOT(68)
#undef TH105_D3D_SLOT
    virtual D3DHResult __stdcall SetSamplerState(unsigned sampler, unsigned type,
                                                 unsigned value) = 0; // 69
#define TH105_D3D_SLOT(N) virtual void __stdcall d3d_slot_##N() = 0;
    TH105_D3D_SLOT(70)
    TH105_D3D_SLOT(71)
    TH105_D3D_SLOT(72)
    TH105_D3D_SLOT(73)
    TH105_D3D_SLOT(74)
    TH105_D3D_SLOT(75)
    TH105_D3D_SLOT(76)
    TH105_D3D_SLOT(77)
    TH105_D3D_SLOT(78)
    TH105_D3D_SLOT(79)
    TH105_D3D_SLOT(80)
    TH105_D3D_SLOT(81)
    TH105_D3D_SLOT(82)
#undef TH105_D3D_SLOT
    virtual D3DHResult __stdcall DrawPrimitiveUP(unsigned primitive_type, unsigned primitive_count,
                                                 const void *vertices,
                                                 unsigned stride) = 0; // 83
#define TH105_D3D_SLOT(N) virtual void __stdcall d3d_slot_##N() = 0;
    TH105_D3D_SLOT(84)
    TH105_D3D_SLOT(85)
    TH105_D3D_SLOT(86)
    TH105_D3D_SLOT(87)
    TH105_D3D_SLOT(88)
#undef TH105_D3D_SLOT
    virtual D3DHResult __stdcall SetFVF(unsigned fvf) = 0; // 89
};

// D3D9 constants used when creating, resetting, or presenting the swap chain.
enum {
    D3DSdkVersion = 32,
    D3DDefaultAdapter = 0,
    D3DDeviceHal = 1,
    D3DDeviceReference = 2,
    D3DCreateMultithreaded = 0x04,
    D3DCreateSoftwareVertexProcessing = 0x20,
    D3DCreateHardwareVertexProcessing = 0x40,
    D3DFormatX8R8G8B8 = 22,
    D3DFormatD24S8 = 75,
    D3DMultisampleNone = 0,
    D3DSwapDiscard = 1,
    D3DPresentDiscardDepthStencil = 2,
    D3DPresentDoNotWait = 1,
    D3DPresentIntervalOne = 1
};
const unsigned D3DPresentIntervalImmediate = 0x80000000u;
const D3DHResult D3DDeviceLost = static_cast<D3DHResult>(0x88760868u);
const D3DHResult D3DDeviceNotReset = static_cast<D3DHResult>(0x88760869u);

struct D3DDisplayMode {
    unsigned width;
    unsigned height;
    unsigned refresh_rate;
    unsigned format;
};

struct D3DPresentParameters {
    unsigned back_buffer_width;
    unsigned back_buffer_height;
    unsigned back_buffer_format;
    unsigned back_buffer_count;
    unsigned multisample_type;
    unsigned multisample_quality;
    unsigned swap_effect;
    D3DWindowHandle device_window;
    int windowed;
    int enable_auto_depth_stencil;
    unsigned auto_depth_stencil_format;
    unsigned flags;
    unsigned fullscreen_refresh_rate;
    unsigned presentation_interval;
};

// GetDeviceCaps writes the whole D3DCAPS9; only TextureCaps is read here.
struct D3DDeviceCaps {
    unsigned char caps_prefix[0x3c];
    unsigned texture_caps;
    unsigned char caps_suffix[0xf0];
};

enum { D3DTextureCapsSquareOnly = 0x20 };

struct IRestore;

struct D3DBackend {
    D3DBackend();
    ~D3DBackend();

    CCriticalSection native;
    D3DUnknown *direct3d;
    D3DDevice9 *device;
    D3DSwapChain9 *swap_chain;
    D3DDeviceCaps caps;
    D3DPresentParameters presentation;
    D3DDisplayMode adapter_display_mode;
    long saved_window_style;
    D3DHResult cooperative_result;
    unsigned unused_before_listeners;
    std::list<IRestore *> reset_listeners;

    void register_reset_listener(IRestore *listener);
};

extern D3DBackend g_d3d_backend;

typedef char D3DPresentParameters_layout[sizeof(D3DPresentParameters) == 0x38 &&
                                                 offsetof(D3DPresentParameters, flags) == 0x2c &&
                                                 offsetof(D3DPresentParameters,
                                                          presentation_interval) == 0x34
                                             ? 1
                                             : -1];
typedef char D3DDisplayMode_layout
    [sizeof(D3DDisplayMode) == 0x10 && offsetof(D3DDisplayMode, format) == 0x0c ? 1 : -1];
typedef char D3DDeviceCaps_layout
    [sizeof(D3DDeviceCaps) == 0x130 && offsetof(D3DDeviceCaps, texture_caps) == 0x3c ? 1 : -1];
typedef char
    D3DBackend_direct3d_offset_must_be_0x1c[offsetof(D3DBackend, direct3d) == 0x1c ? 1 : -1];
typedef char D3DBackend_device_offset_must_be_0x20[offsetof(D3DBackend, device) == 0x20 ? 1 : -1];
typedef char
    D3DBackend_swap_chain_offset_must_be_0x24[offsetof(D3DBackend, swap_chain) == 0x24 ? 1 : -1];
typedef char D3DBackend_caps_offset_must_be_0x28[offsetof(D3DBackend, caps) == 0x28 ? 1 : -1];
typedef char
    D3DBackend_presentation_offset_must_be_0x158[offsetof(D3DBackend, presentation) == 0x158 ? 1
                                                                                             : -1];
typedef char D3DBackend_display_mode_offset_must_be_0x190
    [offsetof(D3DBackend, adapter_display_mode) == 0x190 ? 1 : -1];
typedef char D3DBackend_cooperative_offset_must_be_0x1a4
    [offsetof(D3DBackend, cooperative_result) == 0x1a4 ? 1 : -1];
typedef char D3DBackend_listener_list_offset_must_be_0x1ac
    [offsetof(D3DBackend, reset_listeners) == 0x1ac ? 1 : -1];

void shutdown_d3d_backend();
} // namespace th105
