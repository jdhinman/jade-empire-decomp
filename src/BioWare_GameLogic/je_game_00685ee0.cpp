// Function: je_game_00685ee0
// Address:  0x00685ee0 (216 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:29:37.928Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00685ee0
/*
 * Notes:
 * Implements `CMGObject::GetWeaponHook(int nWeaponType, int nIndex)` in the shooter minigame (`mgobject.cpp`, line 391 / `0x187`, `__thiscall`, `ret 0x8`, called by `0x00686610`), returning the world-space position of a primary or secondary weapon mount point by `const MGVector&`.
 * 
 * Parameters (`__thiscall`):
 * - `this` (`ECX`): `CMGObject` instance holding `CModelHookNode** m_ppPrimaryHooks` at `+0x54` and `CModelHookNode** m_ppSecondaryHooks` at `+0x60`.
 * - `nWeaponType`: Weapon bank selector (`0` = primary hooks, `1` = secondary hooks; any other value triggers an assertion failure).
 * - `nIndex`: Array index into the selected hook-node pointer array.
 * 
 * Algorithm & side effects:
 * 1. Initializes a function-local static `MGVector vResult` (`0x008885e8`, guarded by the bit-0 static init flag at `0x008885f4`) to `(0.0f, 0.0f, 0.0f)` on first call, and initializes a stack `MGQuaternion qOrient` (`[esp+0x00..0x0c]`) to `(w=1.0f, x=0, y=0, z=0)`.
 * 2. Switches on `nWeaponType`:
 *    - `case 0`: Loads `pHookNode = m_ppPrimaryHooks[nIndex]`.
 *    - `case 1`: Loads `pHookNode = m_ppSecondaryHooks[nIndex]`.
 *    - `default`: Logs `"CMGObject::GetWeaponHook(): Unknown weapon id"` via `g_pExoBase->m_pDebug->Assert(0x187, ".\\mgobject.cpp", ...)` (`0x005a3290`) and leaves `pHookNode = NULL`.
 * 3. If `pHookNode` is non-null, queries its world position and orientation via virtual slot 3 (`vtable+0x0c`, `GetWorldTransform(&vResult, &qOrient)`) and returns `vResult`.
 * 4. Otherwise zeroes `vResult` (`z, y, x = 0.0f`) and returns `vResult`.
 * 
 * Compiler codegen notes:
 * - Returning a function-local static `MGVector` with a default constructor emits the exact MSVC 7.1 `test BYTE PTR ds:guard, dl; or DWORD PTR ds:guard, edx` guard, and leaving `pHookNode = NULL` on `default` lets MSVC jump-thread the unknown-weapon path directly into the null-hook zero-and-return block.
 */

struct MGVector {
    float x;
    float y;
    float z;

    MGVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct MGQuaternion {
    float w;
    float x;
    float y;
    float z;

    MGQuaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

struct CExoDebug {
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    uint8_t m_aPad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CModelHookNode {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void GetWorldTransform(MGVector* pOutPos, MGQuaternion* pOutRot); // +0x0c
};

struct CMGObject {
    uint8_t m_aPad00[0x54];
    CModelHookNode** m_ppPrimaryHooks;   // +0x54
    uint8_t m_aPad58[0x08];
    CModelHookNode** m_ppSecondaryHooks; // +0x60

    const MGVector& GetWeaponHook(int nWeaponType, int nIndex);
};

const MGVector& CMGObject::GetWeaponHook(int nWeaponType, int nIndex)
{
    static MGVector vResult;
    MGQuaternion qOrient;
    CModelHookNode* pHookNode = 0;

    switch (nWeaponType) {
    case 0:
        pHookNode = m_ppPrimaryHooks[nIndex];
        break;
    case 1:
        pHookNode = m_ppSecondaryHooks[nIndex];
        break;
    default:
        g_pExoBase->m_pDebug->Assert(0x187, ".\\mgobject.cpp", "CMGObject::GetWeaponHook(): Unknown weapon id");
        break;
    }

    if (pHookNode) {
        pHookNode->GetWorldTransform(&vResult, &qOrient);
        return vResult;
    }

    vResult.z = 0.0f;
    vResult.y = 0.0f;
    vResult.x = 0.0f;
    return vResult;
}
