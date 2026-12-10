// Function: je_render_00647770
// Address:  0x00647770 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:11:03.570Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647770
/*
 * Notes:
 * CCacheFontManager::Clean (0x00647770, 115 B) in Aurora_Renderer_D3D9.cpp tears down cached font manager resources, destroys the primary cached font entry, clears the active font slot array, flushes atlas/renderer state, and logs entry/exit diagnostics via OutputDebugStringA.
 * 
 * Parameters & Key Struct Offsets (CCacheFontManager):
 * - this (ECX -> ESI): CCacheFontManager* instance.
 * - +0x20 (CCachedFontEntry* m_aFonts[0x28]): fixed table of cached font entry pointers (up to 40 slots; slot 0 destroyed via 0x00647630 if non-NULL).
 * - +0xc0 (int m_nFontCount): count of active font slots cleared to NULL and then reset to 0.
 * - External callees: OutputDebugStringA (IAT 0x006e10bc, cached in EBX), ReleaseCachedFontResources (0x00647650), FlushFontAtlasBuffers (0x00647550), ShutdownFontRenderer (0x00643d10).
 * 
 * Algorithm & Side Effects:
 * - Emits "BEGIN CCacheFontManager::Clean()\n" via OutputDebugStringA and calls ReleaseCachedFontResources().
 * - If m_aFonts[0] != NULL, invokes m_aFonts[0]->DestroyEntry() and sets m_aFonts[0] = NULL.
 * - Loops i = 0 .. m_nFontCount - 1 setting m_aFonts[i] = NULL.
 * - Calls FlushFontAtlasBuffers() and ShutdownFontRenderer(), resets m_nFontCount = 0, and emits "END CCacheFontManager::Clean()\n".
 * 
 * Compiler Codegen & Modding Notes:
 * - Declaring OutputDebugStringA with __declspec(dllimport) __stdcall causes MSVC 7.1 to cache the IAT function pointer in EBX across both diagnostic calls and reproduce the aligned pointer-clearing loop across all 34 instructions on first attempt.
 * - Modders replacing game fonts or debugging device-lost font recreation can hook Clean() to verify clean atlas release.
 */

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* lpOutputString);
extern "C" void __cdecl ReleaseCachedFontResources();
extern "C" void __cdecl FlushFontAtlasBuffers();
extern "C" void __cdecl ShutdownFontRenderer();

class CCachedFontEntry {
public:
    void DestroyEntry();
};

class CCacheFontManager {
public:
    unsigned char m_pad00[0x20];
    CCachedFontEntry* m_aFonts[0x28];
    int m_nFontCount;

    void Clean();
};

void CCacheFontManager::Clean() {
    OutputDebugStringA("BEGIN CCacheFontManager::Clean()\n");
    ReleaseCachedFontResources();
    if (m_aFonts[0] != 0) {
        m_aFonts[0]->DestroyEntry();
        m_aFonts[0] = 0;
    }
    for (int i = 0; i < m_nFontCount; ++i) {
        m_aFonts[i] = 0;
    }
    FlushFontAtlasBuffers();
    ShutdownFontRenderer();
    m_nFontCount = 0;
    OutputDebugStringA("END CCacheFontManager::Clean()\n");
}
