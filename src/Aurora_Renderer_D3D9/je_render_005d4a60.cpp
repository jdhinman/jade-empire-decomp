// Function: je_render_005d4a60
// Address:  0x005d4a60 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:51.111Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4a60
/*
 * Notes:
 * Samples Win32 physical memory and publishes available RAM in kilobytes for later renderer/GUI decisions. The function reserves a MEMORYSTATUS record, calls KERNEL32 GlobalMemoryStatus, converts dwAvailPhys to float with the unsigned 32-bit fixup, multiplies by 1/1024 (0.0009765625), and stores the result in the global kilobyte slot. It then calls the follow-up helper at 0x0059be10, which several GUI and renderer paths treat as a flush/sync point. dwLength is not written before the API call in this reconstruction, matching the original listing. Available physical bytes above 2GB rely on the unsigned conversion; a signed cast would mis-scale those machines. Mods that want to fake low memory can hook the stored kilobyte global after this function returns, or intercept GlobalMemoryStatus. The helper call is unconditional, so even a failed memory query still runs the follow-up.
 */

#include "je_common.h"

struct MEMORYSTATUS {
    unsigned long dwLength;
    unsigned long dwMemoryLoad;
    unsigned long dwTotalPhys;
    unsigned long dwAvailPhys;
    unsigned long dwTotalPageFile;
    unsigned long dwAvailPageFile;
    unsigned long dwTotalVirtual;
    unsigned long dwAvailVirtual;
};
extern "C" __declspec(dllimport) void __stdcall GlobalMemoryStatus(MEMORYSTATUS* lpBuffer);
extern float g_fAvailPhysKB;
extern "C" void AfterMemorySample();
extern "C" void FlushGuiEvents() {
    MEMORYSTATUS st;
    GlobalMemoryStatus(&st);
    float fAvail = (float)st.dwAvailPhys;
    g_fAvailPhysKB = fAvail * 0.0009765625f;
    AfterMemorySample();
}
