// Function: je_crt_00526ad0
// Address:  0x00526ad0 (156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:46:29.194Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00526ad0
/*
 * Notes:
 * Subsystem: Visual Model / Resource Reference Texture Slot Management (`CAppearanceDesc`, `CModelVisual`, `CResRef`).
 * 
 * Role: `CAppearanceDesc::SetTexture1(const CResRef& resRef, int bForce)` (`__thiscall`, 2 stack parameters) updates the second texture `CResRef` slot (`+0x30`) and, when attached to a `CModelVisual` (`+0x50`), replaces its corresponding `CTextureResource*` slot (`+0xb8`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, preserved in `esi`): `CAppearanceDesc` instance.
 *   - `+0x30`: `CResRef m_resTexture1` (16-byte resource reference, address cached in `edi`).
 *   - `+0x50`: `CModelVisual* m_pModel` — active visual model, holding `CTextureResource* m_pTexture1` at `+0xb8`.
 * - `resRef` (`[esp+0x20]`, cached in `ebx`): Incoming `CResRef` value to assign.
 * - `bForce` (`[esp+0x2c]`): Non-zero forces a reload even when `resRef == m_resTexture1`.
 * 
 * Algorithm & Side Effects:
 * 1. Tests `resRef != m_resTexture1` (`0x656c20`); if equal and `bForce == 0`, returns early.
 * 2. Assigns `m_resTexture1 = resRef` via `CResRef::operator=` (`0x655020`, returning a 16-byte `CResRef` by value via hidden stack pointer).
 * 3. If `m_pModel` is non-null:
 *    - Deletes any existing `m_pModel->m_pTexture1` via its virtual deleting destructor (`vtable[0](1)`) and clears it to `NULL`.
 *    - If `m_resTexture1.IsValid()` (`0x654ed0`), formats a null-terminated name into `char szName[17]` via `GetResRefStr` (`0x654e70`) and loads the new resource via `CreateTextureFromName(szName)` (`0x5dd770`, `__cdecl`), storing it in `m_pModel->m_pTexture1`.
 * 
 * Compiler Codegen Notes:
 * Exact triplet counterpart of `SetTexture0` (`0x526a30`) and `SetTexture2` (`0x526b70`); `char szName[17]` triggers `/GS` (`__security_check_cookie` at `0x6b2a40`) and overlaps the `CResRef::operator=` temporary in a `0x18`-byte local frame.
 */

struct CResRef {
    char m_resRef[16];

    int operator!=(const CResRef& rhs) const;
    CResRef operator=(const CResRef& rhs);
    int IsValid() const;
    void GetResRefStr(char* szOut) const;
};

struct CTextureResource {
    virtual ~CTextureResource();
};

extern CTextureResource* CreateTextureFromName(const char* szName);

struct CModelVisual {
    unsigned char m_pad00[0xb4];
    CTextureResource* m_pTexture0;
    CTextureResource* m_pTexture1;
    CTextureResource* m_pTexture2;
};

class CAppearanceDesc {
public:
    unsigned char m_pad00[0x20];
    CResRef m_resTexture0;
    CResRef m_resTexture1;
    CResRef m_resTexture2;
    CModelVisual* m_pModel;

    void SetTexture1(const CResRef& resRef, int bForce);
};

void CAppearanceDesc::SetTexture1(const CResRef& resRef, int bForce) {
    if (resRef != m_resTexture1 || bForce) {
        m_resTexture1 = resRef;
        if (m_pModel) {
            if (m_pModel->m_pTexture1) {
                delete m_pModel->m_pTexture1;
                m_pModel->m_pTexture1 = 0;
            }
            if (m_resTexture1.IsValid()) {
                char szName[17];
                m_resTexture1.GetResRefStr(szName);
                m_pModel->m_pTexture1 = CreateTextureFromName(szName);
            }
        }
    }
}
