// Function: je_anim_004feea0
// Address:  0x004feea0 (244 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:40:24.959Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004feea0
/*
 * Notes:
 * Subsystem & Role:
 * `CSkeletonModel::LoadModelFromResRef` (0x004feea0, 244 bytes) is a `__thiscall` method in `Animation_Skeleton.cpp` (called from 0x00500060). It loads an Aurora graphical object (GOB) model from a 16-byte `CResRef` identifier, selecting the asset category string based on the skeleton/object type byte, and records the active model resource reference on success.
 * 
 * Parameters & Key Struct Offsets (`CSkeletonModel`):
 * - `this` (`ECX`): Pointer to `CSkeletonModel`.
 *   - `+0x04` (`m_cModelResRef`, 16 bytes): `CResRef` storing the currently loaded model resource reference.
 *   - `+0x40` (`m_pModel`, 4 bytes): Pointer to the loaded model object returned by `LoadGobModel` (0x005b61b0).
 *   - `+0x50` (`m_nObjectType`, `uint8_t`): Object category selector controlling the model-type string passed to the loader.
 * - `cResRef` (`CResRef`, 16 bytes by value on stack): Resource reference to load.
 * - `nUnused` (`int32_t`, 4 bytes on stack, making total callee cleanup `ret 0x14`): Unused parameter preserved in the method signature.
 * 
 * Algorithm & Side Effects:
 * 1. Converts `cResRef` into a NUL-terminated 17-byte local stack buffer `szResRef[17]` via `CResRef::GetResRefStr` (0x00654e70).
 * 2. Dispatches on `m_nObjectType` via a 6-entry dense jump table (0x004fef7c, values 1..6) calling `LoadGobModel(szResRef, szType, 0, 0, 0)` (0x005b61b0):
 *    - `1`: `"door"`, `2`: `"visualeffect"`, `4`: `"placeable"`, `5`: `"projectile"`, `6`: `"trigger"`, and `3` / `default`: `"body"`.
 * 3. Stores the returned pointer in `m_pModel`. If NULL, returns `0` without modifying `m_cModelResRef`.
 * 4. Otherwise assigns `m_cModelResRef = cResRef` via `CResRef::operator=` (0x00655020, returning `CResRef` by hidden sret pointer into a 16-byte local temporary) and returns `1`.
 * 
 * Edge Cases & Compiler Codegen Details:
 * - The 17-byte `char szResRef[17]` buffer triggers MSVC 7.1 `/GS` stack-cookie generation (`__security_cookie` at `[esp+0x24]`, verified via `__security_check_cookie` at 0x006b2a40 on both exit paths).
 * - Placing `m_pModel = LoadGobModel(...)` inside each switch case causes MSVC `/O2` to tail-merge the `call` / `add esp, 0x14` / store sequence while cycling scratch registers `ecx -> edx -> eax -> ecx -> edx -> eax` across cases, tail-merging the `lea eax` push between case 4 and default.
 */

struct CResRef {
    char m_resRef[16];

    void GetResRefStr(char* szOut);
    CResRef operator=(const CResRef& rhs);
};

extern "C" void* LoadGobModel(
    const char* szName,
    const char* szType,
    int32_t nArg3,
    int32_t nArg4,
    int32_t nArg5
);

class CSkeletonModel {
public:
    uint8_t m_pad00[0x4];
    CResRef m_cModelResRef;
    uint8_t m_pad14[0x2c];
    void*   m_pModel;
    uint8_t m_pad44[0xc];
    uint8_t m_nObjectType;

    int32_t LoadModelFromResRef(CResRef cResRef, int32_t nUnused);
};

int32_t CSkeletonModel::LoadModelFromResRef(CResRef cResRef, int32_t nUnused) {
    char szResRef[17];
    cResRef.GetResRefStr(szResRef);

    switch (m_nObjectType) {
    case 1:
        m_pModel = LoadGobModel(szResRef, "door", 0, 0, 0);
        break;
    case 2:
        m_pModel = LoadGobModel(szResRef, "visualeffect", 0, 0, 0);
        break;
    case 4:
        m_pModel = LoadGobModel(szResRef, "placeable", 0, 0, 0);
        break;
    case 5:
        m_pModel = LoadGobModel(szResRef, "projectile", 0, 0, 0);
        break;
    case 6:
        m_pModel = LoadGobModel(szResRef, "trigger", 0, 0, 0);
        break;
    case 3:
    default:
        m_pModel = LoadGobModel(szResRef, "body", 0, 0, 0);
        break;
    }

    if (m_pModel == 0) {
        return 0;
    }

    m_cModelResRef = cResRef;
    return 1;
}
