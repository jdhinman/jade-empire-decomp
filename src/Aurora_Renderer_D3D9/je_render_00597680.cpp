// Function: je_render_00597680
// Address:  0x00597680 (633 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:35.660Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00597680
/*
 * Notes:
 * Purpose: Configures and applies Direct3D 9 display settings for Jade Empire's Aurora D3D9 renderer (Aurora_Renderer_D3D9.cpp). Accepts an optional DisplaySettings pointer; when non-null it copies the 36-byte struct into global g_DisplaySettings, and when null it reuses g_DisplaySettings in place. It validates adapterIndex against g_NumAdapters, enforces a driver capability flag when driverCap < 0xBD, checks whether any presentation parameter changed relative to the live D3D9 device, selects a windowed or fullscreen display mode plus multisampling level, updates global VSync/render flags, and either creates the D3D9 device or queues a pending reset.
 * 
 * Struct Offsets:
 * - DisplaySettings (size 0x24 / 36 bytes, 9 DWORDs): +0x00 adapterIndex, +0x04 width, +0x08 height, +0x0C bppIndex (bits per pixel computed as (bppIndex + 1) * 16: 0->16-bit, 1->32-bit), +0x10 refreshRate, +0x14 bWindowed, +0x16 bFlag16, +0x17 bFlag17, +0x1C aaLevel, +0x21 bVSync.
 * - AdapterInfo (stride 0x5F4 / 1524 bytes, indexed via ((i<<7)-i)*12): +0x544 driverCap.
 * - MultiSampleEntry: +0x10 multiSampleType.
 * - D3D9DeviceWrapper (embeds D3DPRESENT_PARAMETERS at +0x5AC): +0x5AC backBufferWidth, +0x5B0 backBufferHeight, +0x5B4 backBufferFormat, +0x5BC multiSampleType, +0x5CC windowed, +0x5DC refreshRate, +0x5E4 pAdapter.
 * 
 * ABI & Codegen Rationale: __cdecl free function with 1 stack parameter (DisplaySettings* pSettings in ebp), ebx=1, and a 1-byte stack flag bReset at [esp+0xB]. Copying *pSettings emits rep movsd with ecx=9. Using ternary conversion (bFlag17 ? 1 : 0) and chained assignment (g_Flag2 = g_Flag3 = pSettings->bVSync ? 1 : 0) causes MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy) to emit xor ecx,ecx; cmp byte ptr [ebp+off],cl; setne cl and store ecx to both globals without reloading [ebp+0x21] (instead of emitting movzx and redundant reloads). Returning CreateD3D9Device(pSettings->adapterIndex) when !g_pDevice triggers sibling tail-call optimization.
 * 
 * Edge Cases: Out-of-range adapterIndex logs a warning and resets to 0. If the requested fullscreen mode is not found, settings are overwritten with 640x480, 32-bit (bppIndex=1), 60 Hz and retried; if fallback also fails, the function logs a warning and returns D3DERR_NOTAVAILABLE (0x8876086A) without modifying or resetting the device. Modders adding widescreen or custom refresh rates should check FindDisplayMode and the 640x480 fallback path.
 */

#include "je_common.h"

struct DisplaySettings {
    uint32_t adapterIndex;
    uint32_t width;
    uint32_t height;
    uint32_t bppIndex;
    uint32_t refreshRate;
    bool bWindowed;
    uint8_t pad15;
    bool bFlag16;
    bool bFlag17;
    uint8_t pad18[4];
    uint32_t aaLevel;
    uint8_t pad20;
    bool bVSync;
    uint8_t pad22[2];
};

struct MultiSampleEntry {
    uint32_t pad[4];
    uint32_t multiSampleType;
};

struct DisplayMode;

struct AdapterInfo {
    uint8_t pad000[0x544];
    uint32_t driverCap;
    uint8_t pad548[0x5F4 - 0x548];

    MultiSampleEntry* GetMultiSample(uint32_t aaLevel);
    void SetWindowedMode(uint32_t width, uint32_t height);
    DisplayMode* FindDisplayMode(uint32_t width, uint32_t height, uint32_t bpp, uint32_t refreshRate);
    void SetDisplayMode(DisplayMode* pMode);
    void SetMultiSample(uint32_t aaLevel);
};

struct D3D9DeviceWrapper {
    uint8_t pad000[0x5AC];
    uint32_t backBufferWidth;
    uint32_t backBufferHeight;
    uint32_t backBufferFormat;
    uint32_t backBufferCount;
    uint32_t multiSampleType;
    uint32_t multiSampleQuality;
    uint32_t swapEffect;
    void* hDeviceWindow;
    int32_t windowed;
    int32_t enableAutoDepthStencil;
    uint32_t autoDepthStencilFormat;
    uint32_t flags;
    uint32_t refreshRate;
    uint32_t presentationInterval;
    AdapterInfo* pAdapter;
};

extern DisplaySettings g_DisplaySettings;
extern uint32_t g_NumAdapters;
extern AdapterInfo* g_pAdapters;
extern D3D9DeviceWrapper* g_pDevice;
extern uint32_t g_CurrentAdapter;
extern int32_t g_Flag1;
extern int32_t g_Flag2;
extern int32_t g_Flag3;
extern int32_t g_ResetPending;
extern bool g_bResetFlag;

extern void __cdecl LogWarning(const char* msg);
extern uint8_t __cdecl GetFormatBpp(uint32_t format);
extern void __cdecl SetVSync(bool bVSync);
extern uint32_t __cdecl CreateD3D9Device(uint32_t adapterIndex);

uint32_t __cdecl sub_00597680(DisplaySettings* pSettings)
{
    bool bReset = false;
    if (!pSettings) {
        pSettings = &g_DisplaySettings;
    } else {
        g_DisplaySettings = *pSettings;
    }

    if (pSettings->adapterIndex >= g_NumAdapters) {
        LogWarning("Invalid adapter");
        pSettings->adapterIndex = 0;
    }

    if (g_pAdapters[pSettings->adapterIndex].driverCap < 0xBD) {
        pSettings->bFlag16 = true;
    }

    if (g_pDevice) {
        if (pSettings->adapterIndex != g_CurrentAdapter ||
            pSettings->width != g_pDevice->backBufferWidth ||
            pSettings->height != g_pDevice->backBufferHeight ||
            g_pDevice->pAdapter->GetMultiSample(pSettings->aaLevel)->multiSampleType != g_pDevice->multiSampleType ||
            (pSettings->bppIndex + 1) * 16 != GetFormatBpp(g_pDevice->backBufferFormat) ||
            pSettings->refreshRate != g_pDevice->refreshRate)
        {
            bReset = true;
        }
        if (pSettings->bWindowed == !g_pDevice->windowed) {
            bReset = true;
        }
    }

    if (!g_pDevice || bReset) {
        if (pSettings->bWindowed) {
            g_pAdapters[pSettings->adapterIndex].SetWindowedMode(pSettings->width, pSettings->height);
        } else {
            DisplayMode* pMode = g_pAdapters[pSettings->adapterIndex].FindDisplayMode(
                pSettings->width,
                pSettings->height,
                (pSettings->bppIndex + 1) * 16,
                pSettings->refreshRate);
            if (!pMode) {
                LogWarning("Mode not found");
                pSettings->width = 640;
                pSettings->height = 480;
                pSettings->bppIndex = 1;
                pSettings->refreshRate = 60;
                pMode = g_pAdapters[pSettings->adapterIndex].FindDisplayMode(640, 480, 32, 60);
                if (!pMode) {
                    LogWarning("Fallback mode not found");
                    return 0x8876086A;
                }
            }
            g_pAdapters[pSettings->adapterIndex].SetDisplayMode(pMode);
        }
        g_pAdapters[pSettings->adapterIndex].SetMultiSample(pSettings->aaLevel);
    }

    g_Flag1 = pSettings->bFlag17 ? 1 : 0;
    g_Flag2 = g_Flag3 = pSettings->bVSync ? 1 : 0;

    if (!g_pDevice) {
        return CreateD3D9Device(pSettings->adapterIndex);
    }

    SetVSync(pSettings->bVSync);
    if (bReset) {
        g_ResetPending = 1;
        g_bResetFlag = true;
    }
    g_CurrentAdapter = pSettings->adapterIndex;
    return 0;
}
