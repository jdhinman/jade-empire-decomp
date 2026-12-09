// Function: je_crt_00526b70
// Address:  0x00526b70 (156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:46:45.516Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00526b70
/*
 * Notes:
 * Subsystem: Visual Model / Resource Reference Texture Slot Management (`CAppearanceDesc`, `CModelVisual`, `CResRef`).
 * 
 * Role: `CAppearanceDesc::SetTexture2(const CResRef& resRef, int bForce)` (`__thiscall`, 2 stack parameters) updates the third texture `CResRef` slot (`+0x40`) and, when attached to a `CModelVisual` (`+0x50`), replaces its corresponding `CTextureResource*` slot (`+0xbc`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, preserved in `esi`): `CAppearanceDesc` instance.
 *   - `+0x40`: `CResRef m_resTexture2` (16-byte resource reference, address cached in `edi`).
 *   - `+0x50`: `CModelVisual* m_pModel` — active visual model, holding `CTextureResource* m_pTexture2` at `+0xbc`.
 * - `resRef` (`[esp+0x20]`, cached in `ebx`): Incoming `CResRef` value to assign.
 * - `bForce` (`[esp+0x2c]`): Non-zero forces a reload even when `resRef == m_resTexture2`.
 * 
 * Algorithm & Side Effects:
 * 1. Tests `resRef != m_resTexture2` (`0x656c20`); if equal and `bForce == 0`, returns early.
 * 2. Assigns `m_resTexture2 = resRef` via `CResRef::operator=` (`0x655020`, returning a 16-byte `CResRef` by value via hidden stack pointer).
 * 3. If `m_pModel` is non-null:
 *    - Deletes any existing `m_pModel->m_pTexture2` via its virtual deleting destructor (`vtable[0](1)`) and clears it to `NULL`.
 *    - If `m_resTexture2.IsValid()` (`0x654ed0`), formats a null-terminated name into `char szName[17]` via `GetResRefStr` (`0x654e70`) and loads the new resource via `CreateTextureFromName(szName)` (`0x5dd770`, `__cdecl`), storing it in `m_pModel->m_pTexture2`.
 * 
 * Compiler Codegen Notes:
 * Third member of the `SetTexture0`/`SetTexture1`/`SetTexture2` triplet (`0x526a30`, `0x526ad0`, `0x526b70`); `char szName[17]` activates `/GS` (`__security_check_cookie` at `0x6b2a40`) and shares the `0x14`-byte buffer region with the by-value `CResRef::operator=` return temporary inside the `0x18`-byte local frame.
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

    void SetTexture2(const CResRef& resRef, int bForce);
};

void CAppearanceDesc::SetTexture2(const CResRef& resRef, int bForce) {
    if (resRef != m_resTexture2 || bForce) {
        m_resTexture2 = resRef;
        if (m_pModel) {
            if (m_pModel->m_pTexture2) {
                delete m_pModel->m_pTexture2;
                m_pModel->m_pTexture2 = 0;
            }
            if (m_resTexture2.IsValid()) {
                char szName[17];
                m_resTexture2.GetResRefStr(szName);
                m_pModel->m_pTexture2 = CreateTextureFromName(szName);
            }
        }
    }
}
