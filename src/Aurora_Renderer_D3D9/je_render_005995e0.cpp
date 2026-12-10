// Function: je_render_005995e0
// Address:  0x005995e0 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:56:55.311Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005995e0
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora D3D9 texture loader (`CAurTexture` in `Aurora_Renderer_D3D9.cpp`). Validates consistency between a texture's decoded pixel byte width (`m_nBytesPerPixel`) and its configured normal-map mode (`m_nNormalMapMode`) during texture initialization, downgrading invalid 32-bit normal-map flags on 8-bit textures.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CAurTexture*` in `ecx` (preserved in `esi`).
 * - `+0x64` (`m_nBytesPerPixel`, `int`): pixel stride in bytes (`1` indicates an 8-bit paletted or grayscale texture).
 * - `+0xa8` (`m_nNormalMapMode`, `int`): `0` = not a normal map, `1` = 8-bit height/bump map, other non-zero = 32-bit normal map.
 * - Virtual slot `+0x58` (`GetTextureName()`): returns `const char*` name of the texture resource.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_nNormalMapMode != 0` and `m_nBytesPerPixel == 1`:
 *    - If `m_nNormalMapMode != 1`, copies up to 64 bytes of `GetTextureName()` into a stack buffer `szName[64]` via `strncpy`, null-terminates `szName[63] = 0`, and formats the diagnostic string `"Texture %s is an 8bit texture but is marked as a 32 bit normal map."` into a 256-byte buffer `szWarning[256]` via `sprintf` (diagnostic logging macro stripped in release builds).
 *    - Forces `m_nNormalMapMode = 1` so downstream D3D9 surface creation treats the 8-bit asset safely.
 * 2. Always returns `true` (`al = 1`).
 * 
 * Modding & Codegen Notes:
 * Custom texture packs that mistakenly tag 8-bit bump textures as 32-bit normal maps in TXI metadata are silently coerced to mode `1` here. Compiled with MSVC 7.1 `/GS` stack cookie protection (`sub esp, 0x144` = 64 + 256 + 4 cookie bytes) and `__security_check_cookie` at `0x6b2a40`.
 */

extern "C" {
char* strncpy(char* szDest, const char* szSrc, unsigned int nCount);
int sprintf(char* szDest, const char* szFormat, ...);
}

class CAurTexture {
public:
    unsigned char m_pad04[0x60];
    int m_nBytesPerPixel;
    unsigned char m_pad68[0x40];
    int m_nNormalMapMode;

    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual const char* GetTextureName();

    bool ValidateNormalMapFormat();
};

bool CAurTexture::ValidateNormalMapFormat() {
    char szName[64];
    char szWarning[256];
    if (m_nNormalMapMode != 0 && m_nBytesPerPixel == 1) {
        if (m_nNormalMapMode != 1) {
            strncpy(szName, GetTextureName(), 64);
            szName[63] = 0;
            sprintf(szWarning, "Texture %s is an 8bit texture but is marked as a 32 bit normal map.", szName);
        }
        m_nNormalMapMode = 1;
    }
    return true;
}
