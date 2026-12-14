// Function: je_render_0061ca00
// Address:  0x0061ca00 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:36:23.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061ca00
/*
 * Notes:
 * Subsystem & Role:
 * Parameterized constructor (`CAurShaderDistortPassEx::CAurShaderDistortPassEx(void*)`, installing vtable `0x0070cc28`, adjacent to `channelscale`, `channeltranslate`, `distort`, `distortangle`, and `distortionamplitude`) in `Aurora_Renderer_D3D9.cpp`.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` constructor convention (`this` in `ECX`, `void* pOwner` at `[esp+0x4]`, callee-cleaned via `ret 0x4`, returning `this` in `EAX`):
 * - `this + 0x00..+0x37`: `CAurShaderDistortBase` base sub-object constructed via `0x0061c860(pOwner)`.
 * - `this + 0x38` (`m_nChannelMode`): 32-bit field zero-initialized.
 * - `this + 0x3c` (`m_nChannelFlags`): 32-bit field zero-initialized.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `pOwner` into `EAX`, preserves `ESI`, pushes `pOwner`, caches `this` in `ESI`, and calls base constructor `CAurShaderDistortBase::CAurShaderDistortBase(pOwner)` (`0x0061c860`).
 * 2. Clears `EAX` (`xor eax, eax`), zeroes `[esi+0x38]` and `[esi+0x3c]`, and installs vtable `0x0070cc28` into `[esi]`.
 * 3. Returns `this` in `EAX`, restores `ESI`, and cleans the 4-byte argument (`ret 0x4`).
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, constructing a derived class with a 0x38-byte base and two zero-initialized fields schedules the vtable store after the two zero stores, matching all 12 instructions (33 bytes) with zero stack delta.
 */

class CAurShaderDistortBase {
public:
    unsigned char m_pad04[0x34];

    CAurShaderDistortBase(void* pOwner);
    virtual ~CAurShaderDistortBase();
};

class CAurShaderDistortPassEx : public CAurShaderDistortBase {
public:
    int m_nChannelMode;
    int m_nChannelFlags;

    CAurShaderDistortPassEx(void* pOwner);
    virtual ~CAurShaderDistortPassEx();
};

CAurShaderDistortPassEx::CAurShaderDistortPassEx(void* pOwner)
    : CAurShaderDistortBase(pOwner)
    , m_nChannelMode(0)
    , m_nChannelFlags(0)
{
}
