// Function: je_crt_006e01d0
// Address:  0x006e01d0 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:59:25.510Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e01d0
/*
 * Notes:
 * InitGlobalDisplayConfig (0x006e01d0, Engine_Runtime_CRT.cpp) is a CRT dynamic initializer thunk in .CRT$XCU that constructs the global CAuroraDisplayConfig singleton at 0x008885b0 and registers its process-exit destructor.
 * 
 * Parameters and Calling Convention:
 * - __cdecl with zero parameters and void return, conforming to the MSVC CRT _PVFV initializer callback signature invoked by _initterm before WinMain.
 * 
 * Struct Offsets and Algorithm:
 * 1. Loads the static address of g_DisplayConfig (0x008885b0) into ECX and calls its __thiscall constructor at 0x00596800 (Aurora renderer subsystem).
 * 2. The constructor sets default video configuration fields: adapter index (+0x0) = 0, width (+0x4) = 640 (0x280), height (+0x8) = 480 (0x1e0), display mode (+0xc) = 1, refresh rate (+0x10) = 60 Hz (0x3c), and boolean flags at +0x14..+0x17 = (0, 0, 0, 1).
 * 3. Pushes the paired atexit destructor thunk (0x006e0aa0) and calls CRT atexit (0x006b2d68) for clean shutdown teardown.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) emits the canonical 22-byte frameless initializer thunk: mov ecx, <addr> / call ctor / push <addr> / call atexit / pop ecx / ret.
 */

#include "je_common.h"

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CAuroraDisplayConfig {
public:
    void Construct();
    uint32_t m_nAdapterIndex;
    uint32_t m_nWidth;
    uint32_t m_nHeight;
    uint32_t m_nDisplayMode;
    uint32_t m_nRefreshRate;
    uint8_t m_bWindowed;
    uint8_t m_bVSync;
    uint8_t m_bAntiAlias;
    uint8_t m_bHardwareTnL;
};

extern CAuroraDisplayConfig g_DisplayConfig;
extern void __cdecl DestroyGlobalDisplayConfig();

void __cdecl InitGlobalDisplayConfig() {
    g_DisplayConfig.Construct();
    atexit(DestroyGlobalDisplayConfig);
}
