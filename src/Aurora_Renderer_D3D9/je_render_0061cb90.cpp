// Function: je_render_0061cb90
// Address:  0x0061cb90 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:50:57.508Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061cb90
/*
 * Notes:
 * Role & Subsystem:
 * Derived class constructor for an Aurora D3D9 renderer effect/controller object (`CAuroraRenderEffect::CAuroraRenderEffect`, `Aurora_Renderer_D3D9.cpp`), invoked from `0x0059c070` to construct a polymorphic subclass on top of the 0x38-byte base class initialized by `0x0061c860`.
 * 
 * Parameters & Layout:
 * Uses x86 `__thiscall` (`this` in `ECX`, one 32-bit pointer argument `pOwner` at `[esp+4]`, `ret 0x4`) and returns `this` in `EAX` per the MSVC constructor ABI:
 * - `this + 0x00`: derived vtable pointer (`0x0070cc64`, whose first slot points to `0x0061cbc0`).
 * - `this + 0x00..0x37`: `CAuroraRenderBase` base sub-object initialized via `0x0061c860(pOwner)`.
 * - `this + 0x38`: `float m_fScale` — initialized to `1.0f` (`0x3f800000`).
 * - `this + 0x3c`: `int m_nField3C` — zero-initialized.
 * - `this + 0x40`: `int m_nField40` — zero-initialized.
 * - `this + 0x44`: `unsigned char m_bEnabled` — initialized to `1`.
 * - `this + 0x45`: `unsigned char m_bDirty` — initialized to `0`.
 * 
 * Algorithm & Compiler Codegen:
 * Preserves `this` in `esi`, forwards `pOwner` to the base constructor `0x0061c860`, and then initializes all derived members and installs the derived vtable pointer. Under MSVC 7.1 `/O2 /Oy`, `xor eax, eax` is hoisted to group the zero stores (`+0x3c`, `+0x40`, `+0x45`) ahead of the immediate stores for the vtable (`0x0070cc64`), `1.0f` (`0x3f800000`), and `m_bEnabled` (`1`), with no EH unwind frame since no member constructors can throw.
 */

class CAuroraRenderBase {
public:
    CAuroraRenderBase(void* pOwner);
    virtual ~CAuroraRenderBase();

    unsigned char m_pad04[0x34];
};

class CAuroraRenderEffect : public CAuroraRenderBase {
public:
    float m_fScale;
    int m_nField3C;
    int m_nField40;
    unsigned char m_bEnabled;
    unsigned char m_bDirty;

    CAuroraRenderEffect(void* pOwner);
    virtual ~CAuroraRenderEffect();
};

CAuroraRenderEffect::CAuroraRenderEffect(void* pOwner)
    : CAuroraRenderBase(pOwner) {
    m_fScale = 1.0f;
    m_nField3C = 0;
    m_nField40 = 0;
    m_bEnabled = 1;
    m_bDirty = 0;
}
