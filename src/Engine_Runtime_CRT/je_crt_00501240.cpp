// Function: je_crt_00501240
// Address:  0x00501240 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:02:53.069Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00501240
/*
 * Notes:
 * Subsystem & Role:
 * Aurora visual-effect loader method (`CVisualEffectNode::LoadEffect`). Converts the by-value `CResRef` parameter into a NUL-terminated ASCII name, loads the corresponding `"visualeffect"` model asset, stores the resource reference on success, starts the effect via virtual dispatch, and returns a boolean success code.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): `CVisualEffectNode` instance.
 *   - `+0x04..+0x13`: `CResRef m_resRef` (16-byte resource reference).
 *   - `+0x40`: `CAurVisualEffect* m_pVisualEffect`.
 * - `resRef` (16 bytes by value at `[esp+0x30]` after `sub esp, 0x28; push esi`): resource reference to load.
 * - `nFlags` (unused 4-byte parameter; total `ret 0x14`).
 * - `CAurVisualEffect`: virtual method `StartEffect()` at vtable offset `+0x158` (slot 86).
 * 
 * Algorithm & Side Effects:
 * 1. Extracts `resRef` into a 17-byte stack string `szResName` via `CResRef::GetResRefStr` (`0x654E70`).
 * 2. Calls `LoadVisualEffectModel(szResName, "visualeffect", 0, 0, 0)` (`0x5B61B0`, `__cdecl`) and stores the returned pointer in `m_pVisualEffect`.
 * 3. If `m_pVisualEffect == NULL`, returns `0`.
 * 4. Copies `resRef` into `m_resRef` via `CResRef::operator=` (`0x655020`), calls `m_pVisualEffect->StartEffect()`, and returns `1`.
 * 
 * Compiler Codegen Details:
 * - The 17-byte `char szResName[17]` (padded to 20 bytes) plus the 16-byte sret temporary for `CResRef::operator=` and the 4-byte `/GS` security cookie produce the exact `sub esp, 0x28` stack frame with `__security_check_cookie` on both return paths.
 */

class CResRef {
public:
    char m_szResRef[16];

    void GetResRefStr(char* pszOut);
    CResRef operator=(const CResRef& rhs);
};

class CAurVisualEffect {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70(); virtual void V71();
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85();
    virtual void StartEffect();
};

extern CAurVisualEffect* LoadVisualEffectModel(const char* pszName, const char* pszCategory, int a, int b, int c);

class CVisualEffectNode {
public:
    unsigned char m_pad00[0x04];
    CResRef m_resRef;
    unsigned char m_pad14[0x2C];
    CAurVisualEffect* m_pVisualEffect;

    int LoadEffect(CResRef resRef, int nFlags);
};

int CVisualEffectNode::LoadEffect(CResRef resRef, int nFlags) {
    char szResName[17];
    resRef.GetResRefStr(szResName);
    m_pVisualEffect = LoadVisualEffectModel(szResName, "visualeffect", 0, 0, 0);
    if (m_pVisualEffect == 0) {
        return 0;
    }
    m_resRef = resRef;
    m_pVisualEffect->StartEffect();
    return 1;
}
