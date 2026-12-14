// Function: je_crt_004f71b0
// Address:  0x004f71b0 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:57:34.038Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f71b0
/*
 * Notes:
 * Computes a candidate 3D target position on `CCameraController`, validates it via virtual hook, and either commits the new position to `m_vPosition` or invokes the rejection callback.
 * 
 * Parameters & Key Fields:
 * - `this` (`CCameraController*`, `__thiscall` in `ECX`):
 *   - `+0x00`: vtable with `ValidatePosition(Vector*)` at `+0x14` (slot 5) and `OnPositionRejected(Vector*, int)` at `+0x18` (slot 6).
 *   - `+0x08` (`m_vPosition`, `Vector`): Current committed 3D position.
 * - `nArg` (`int`): Context flag forwarded to `OnPositionRejected()` if validation fails.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nResult = 1` and zero-initializes local `Vector vPos = {0, 0, 0}`.
 * 2. Calls `ComputeNextPosition(&vPos)`. If it returns zero, leaves `m_vPosition` unchanged and returns `1`.
 * 3. Otherwise calls virtual `ValidatePosition(&vPos)`:
 *    - If validation fails (`0`), calls virtual `OnPositionRejected(&vPos, nArg)` and returns `0` (`nResult = 0`).
 *    - If validation succeeds, copies `vPos` into `m_vPosition` (`+0x08..+0x10`) and returns `1`.
 * 
 * Compiler Codegen:
 * Declaring `int nResult = 1;` before zeroing `vPos` and assigning `nResult = 0;` on the rejection path (allowing MSVC 7.1 to tail-duplicate the `xor eax, eax; ret 4` epilogue) reproduces the exact `mov edi, 1` scheduling at L6.
 */

struct Vector {
    float x, y, z;
};

struct CCameraController {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual int ValidatePosition(Vector* pPos);
    virtual void OnPositionRejected(Vector* pPos, int nArg);

    unsigned char m_pad04[0x04];
    Vector m_vPosition;

    int ComputeNextPosition(Vector* pOutPos);
    int UpdateTargetPosition(int nArg);
};

int CCameraController::UpdateTargetPosition(int nArg) {
    int nResult = 1;
    Vector vPos;
    vPos.x = 0.0f;
    vPos.y = 0.0f;
    vPos.z = 0.0f;

    if (ComputeNextPosition(&vPos)) {
        if (!ValidatePosition(&vPos)) {
            OnPositionRejected(&vPos, nArg);
            nResult = 0;
        } else {
            m_vPosition = vPos;
        }
    }
    return nResult;
}
