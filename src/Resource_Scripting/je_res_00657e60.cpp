// Function: je_res_00657e60
// Address:  0x00657e60 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:07:53.734Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657e60
/*
 * Notes:
 * Subsystem: Aurora Resource Manager Base Class (`CRes::~CRes`, Resource_Scripting.cpp / `exoresman.cpp`).
 * Role: Virtual destructor for base resource objects (`CRes`), asserting and logging an error diagnostic with the leaking resource ID if the object is destroyed while its demand reference count (`m_nDemands`) is still non-zero, and then invoking `Dump(1)` to release resource data.
 * 
 * Parameters & Key Struct Offsets (`CRes*` in `ecx`):
 * - `+0x00`: vtable pointer restored to `CRes` vtable (`0x70fda4`).
 * - `+0x04`: `unsigned short m_nDemands` (active demand reference count; compared `> 0` via unsigned `jbe`).
 * - `+0x08`: `int m_nResId` (resource identifier logged as `%ld` when destroyed while still demanded).
 * 
 * Algorithm & Side Effects:
 * Installs the `CRes` vtable pointer (`0x70fda4`). If `m_nDemands > 0`, reports an assertion at `exoresman.cpp` line `0x430` (`1072`) via `0x5a3290`, formats `"ExoResMan.cpp CRes::~CRes(): CRes destroyed while still in demand. RESID: %ld\n"` with `m_nResId` (`0x654070`), flushes (`0x59f580`) and finalizes (`0x59f310`) the log entry using channel global `0x70fa18`. Finally calls `Dump(1)` (`0x657d10`) unconditionally to free any resident resource payload. Modders debugging resource leaks can breakpoint `0x657e70` to catch resources destroyed with outstanding demand counts.
 */

extern int g_nResLogChannel;

class CAssertHandler {
public:
    void AssertFail(int nLine, const char* sFile, const char* sMsg);
    void FlushLogChannel(CAssertHandler* pSelf, int nChannel);
    void EndLogEntry(int nChannel);
};

extern "C" void LogPrintf(CAssertHandler* pAssert, const char* sFmt, ...);

struct CExoApp {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pAssert;
};

extern CExoApp* g_pApp;

class CRes {
public:
    unsigned short m_nDemands;        // +0x04
    unsigned short m_nPad06;
    int m_nResId;                     // +0x08

    void Dump(int bRemove);
    virtual ~CRes();
};

CRes::~CRes() {
    if (m_nDemands > 0) {
        g_pApp->m_pAssert->AssertFail(0x430, ".\\exoresman.cpp", 0);
        LogPrintf(g_pApp->m_pAssert, "ExoResMan.cpp CRes::~CRes(): CRes destroyed while still in demand. RESID: %ld\n", m_nResId);
        g_pApp->m_pAssert->FlushLogChannel(g_pApp->m_pAssert, g_nResLogChannel);
        g_pApp->m_pAssert->EndLogEntry(g_nResLogChannel);
    }
    Dump(1);
}
