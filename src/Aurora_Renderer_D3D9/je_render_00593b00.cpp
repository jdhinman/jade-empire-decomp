// Function: je_render_00593b00
// Address:  0x00593b00 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:11:40.783Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593b00
/*
 * Notes:
 * CLtiImmRender::Begin(int nPrimitiveType) (Aurora_Renderer_D3D9.cpp / `.\Lti\ImmRender.cpp` line 145, __thiscall, 93 bytes) starts an immediate-mode D3D9 primitive batch by locking the dynamic vertex buffer with `D3DLOCK_DISCARD` (`0x2000`) and resetting the active vertex color to the global default.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CLtiImmRender*`, in `esi`): vtable at `+0x00` (`SetVertexColor` at `+0x08`), `IDirect3DVertexBuffer9* m_pVertexBuffer` at `+0x04`, `void* m_pLockedVerts` at `+0x08`, `int m_nVertexCount` at `+0x10`, and `int m_nPrimitiveType` at `+0x18`.
 * - `nPrimitiveType` (`int`): D3D primitive type stored in `m_nPrimitiveType`.
 * - `g_nDefaultVertexColor` (`0x75bea0`, initialized to `0xffffffff`): default ARGB vertex color passed to virtual `SetVertexColor(2, g_nDefaultVertexColor)`.
 * 
 * Algorithm & Edge Cases:
 * 1. Returns `false` immediately if `m_pVertexBuffer == NULL`.
 * 2. Stores `m_nPrimitiveType = nPrimitiveType` and resets `m_nVertexCount = 0`.
 * 3. Calls `IDirect3DVertexBuffer9::Lock(0, 0, &m_pLockedVerts, 0x2000)` (COM `__stdcall` vtable offset `+0x2c`).
 * 4. Passes the `HRESULT` to `CheckD3DError(hr, ".\\Lti\\ImmRender.cpp", 0x91)` (at 0x00596e00); returns `false` if the call reports an error (`al != 0`).
 * 5. Calls virtual `SetVertexColor(2, g_nDefaultVertexColor)` and returns `true`.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2 /Oy` preserves `this` in `esi`, shares the `xor al, al; pop esi; ret 4` failure epilogue across both the null-VB check and the `CheckD3DError` branch, and emits `mov al, 1` on success.
 */

struct IDirect3DVertexBuffer9 {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual long __stdcall Lock(unsigned int OffsetToLock, unsigned int SizeToLock, void** ppbData, unsigned int Flags);
};

bool CheckD3DError(long hr, const char* pszFile, int nLine);
extern unsigned int g_nDefaultVertexColor;

class CLtiImmRender {
public:
    IDirect3DVertexBuffer9* m_pVertexBuffer;
    void* m_pLockedVerts;
    unsigned int m_nPad0C;
    int m_nVertexCount;
    unsigned int m_nPad14;
    int m_nPrimitiveType;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void SetVertexColor(int nMode, unsigned int nColor);

    bool Begin(int nPrimitiveType);
};

bool CLtiImmRender::Begin(int nPrimitiveType) {
    if (!m_pVertexBuffer) {
        return false;
    }

    m_nPrimitiveType = nPrimitiveType;
    m_nVertexCount = 0;
    long hr = m_pVertexBuffer->Lock(0, 0, &m_pLockedVerts, 0x2000);
    if (CheckD3DError(hr, ".\\Lti\\ImmRender.cpp", 0x91)) {
        return false;
    }

    SetVertexColor(2, g_nDefaultVertexColor);
    return true;
}
