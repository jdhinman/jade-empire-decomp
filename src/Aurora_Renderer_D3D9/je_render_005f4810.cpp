// Function: je_render_005f4810
// Address:  0x005f4810 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:14:34.210Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f4810
/*
 * Notes:
 * Subsystem & Role:
 * Aurora D3D9 renderer material validation helper CAuroraMaterial::ValidateBumpMap in Aurora_Renderer_D3D9.cpp. Verifies that the material's attached bump-map texture (offset +0x4C) uses a supported bump/normal-map pixel format; if an invalid bump map is detected, displays a Win32 system-modal warning MessageBoxA, releases the texture, clears m_pBumpMap to NULL, and returns false.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CAuroraMaterial* with CAuroraTexture* m_pBumpMap at +0x4C.
 * - CAuroraTexture virtual interface:
 *   - vtable +0x18 (slot 6): virtual bool IsValidFormat().
 *   - vtable +0x28 (slot 10): virtual bool IsBumpMap().
 *   - vtable +0x30 (slot 12): virtual bool IsValidBumpFormat().
 *   - vtable +0x58 (slot 22): virtual const char* GetName().
 * 
 * Algorithm & Side Effects:
 * 1. Returns false immediately if m_pBumpMap == NULL.
 * 2. Evaluates m_pBumpMap->IsBumpMap() && !m_pBumpMap->IsValidFormat() && !m_pBumpMap->IsValidBumpFormat().
 * 3. If the bump map is invalid, formats "Invalid bumpmap: %s.tga" into a 256-byte stack buffer via FormatBuffer (0x005D5030), displays MessageBoxA(NULL, szMessage, "Invalid Bumpmap!", 0x1030), releases the texture via ReleaseTexture (0x00599690), sets m_pBumpMap = NULL, and returns false.
 * 4. Otherwise returns true.
 * 
 * Compiler Codegen Notes:
 * The 256-byte local char buffer triggers MSVC 7.1 /GS cookie protection (0x104-byte stack frame with __security_check_cookie in both return epilogues), and combining the three virtual checks into a single compound if places the return true epilogue at the function tail across all 55 instructions.
 */

#include <windows.h>

extern "C" {
    int __cdecl FormatBuffer(char* szBuf, int nSize, const char* szFmt, ...);
    void __cdecl ReleaseTexture(void* pTexture);
}

class CAuroraTexture {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5();
    virtual bool IsValidFormat();
    virtual void V7(); virtual void V8(); virtual void V9();
    virtual bool IsBumpMap();
    virtual void V11();
    virtual bool IsValidBumpFormat();
    virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16();
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21();
    virtual const char* GetName();
};

class CAuroraMaterial {
public:
    unsigned char m_pad00[0x4c];
    CAuroraTexture* m_pBumpMap;

    bool ValidateBumpMap();
};

bool CAuroraMaterial::ValidateBumpMap() {
    if (m_pBumpMap == 0) {
        return false;
    }

    if (m_pBumpMap->IsBumpMap() && !m_pBumpMap->IsValidFormat() && !m_pBumpMap->IsValidBumpFormat()) {
        char szMessage[256];
        FormatBuffer(szMessage, 256, "Invalid bumpmap: %s.tga", m_pBumpMap->GetName());
        MessageBoxA(0, szMessage, "Invalid Bumpmap!", 0x1030);
        ReleaseTexture(m_pBumpMap);
        m_pBumpMap = 0;
        return false;
    }

    return true;
}
