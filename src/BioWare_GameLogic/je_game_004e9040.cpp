// Function: je_game_004e9040
// Address:  0x004e9040 (272 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:16:47.560Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e9040
/*
 * Notes:
 * CCameraOffsetTracker::FlushOffset (VA 0x004e9040, 272 bytes) flushes a pending 3D camera/scene displacement offset (__thiscall, 0 stack arguments) into the client scene mover when non-zero, then resets both the accumulated offset and anchor origin vectors to zero.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `edi`): `CCameraOffsetTracker*`:
 *   - `+0x30`: `CVector m_vOffset` (12-byte accumulated displacement vector; pointer held in `esi`)
 *   - `+0x3c`: `CVector m_vOrigin` (12-byte reference camera anchor position)
 * - `g_pAppManager` (0x0076c924):
 *   - `+0xa0`: `CClientExoApp* m_pClientExoApp` (`GetActiveCamera()` at 0x00424700 returning a `CCameraState*` with `CVector m_vPosition` at `+0x44`; `CSceneMover* m_pSceneMover` at `+0x124` with virtual `CVector ApplyDisplacement(CVector)` at vtable `+0x20`).
 * 
 * Algorithm & Side Effects:
 * 1. Compares `m_vOffset` against `CVector(0.0f, 0.0f, 0.0f)` via `operator==(const CVector&, const CVector&)` (0x005c2930, `__cdecl`).
 * 2. When `m_vOffset` is non-zero, queries `g_pAppManager->m_pClientExoApp->GetActiveCamera()`, computes `vTarget = (pCamera->m_vPosition - m_vOrigin) + m_vOffset`, and passes `vTarget` by value to `m_pSceneMover->ApplyDisplacement(vTarget)` (discarding the returned `CVector`).
 * 3. Unconditionally resets `m_vOffset = CVector(0.0f, 0.0f, 0.0f)` and `m_vOrigin = CVector(0.0f, 0.0f, 0.0f)`.
 * 
 * Compiler Codegen Notes:
 * - Declaring `CVector` with explicit constructors (`CVector()`, `CVector(float, float, float)`) and inline `operator-`/`operator+` makes MSVC 7.1 `/O2` allocate a 0x18-byte stack frame for the two 12-byte temporaries, pass the hidden return-value buffer pointer (`lea eax, [esp+0x24]; push eax`) after the 12-byte `sub esp, 0xc` value argument, and round-trip the zero-vector resets through `[esp+0xc..0x14]`, matching all 74 instructions.
 */

#include "je_common.h"

struct CVector {
    float x, y, z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

extern int32_t operator==(const CVector& a, const CVector& b);

inline CVector operator-(const CVector& a, const CVector& b) {
    return CVector(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline CVector operator+(const CVector& a, const CVector& b) {
    return CVector(a.x + b.x, a.y + b.y, a.z + b.z);
}

struct CCameraState {
    uint8_t m_pad00[0x44];
    CVector m_vPosition;
};

struct CSceneMover {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual CVector ApplyDisplacement(CVector vDelta);
};

struct CClientExoApp {
    uint8_t m_pad00[0x124];
    CSceneMover* m_pSceneMover;

    CCameraState* GetActiveCamera();
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

struct CCameraOffsetTracker {
    uint8_t m_pad00[0x30];
    CVector m_vOffset;
    CVector m_vOrigin;

    void FlushOffset();
};

void CCameraOffsetTracker::FlushOffset() {
    if (!(m_vOffset == CVector(0.0f, 0.0f, 0.0f))) {
        CCameraState* pCamera = g_pAppManager->m_pClientExoApp->GetActiveCamera();
        CVector vTarget = (pCamera->m_vPosition - m_vOrigin) + m_vOffset;
        g_pAppManager->m_pClientExoApp->m_pSceneMover->ApplyDisplacement(vTarget);
    }
    m_vOffset = CVector(0.0f, 0.0f, 0.0f);
    m_vOrigin = CVector(0.0f, 0.0f, 0.0f);
}
