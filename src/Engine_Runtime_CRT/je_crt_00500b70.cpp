// Function: je_crt_00500b70
// Address:  0x00500b70 (225 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:15:51.158Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500b70
/*
 * Notes:
 * Applies or clears an overlay texture on a visual effect model for special layer ID 0xfe, or delegates all other layer IDs to the base visual effect class (Engine_Runtime_CRT.cpp).
 * 
 * Parameters and Struct Layout (CModelVisualEffect, __thiscall, ret 0x1c):
 * - this (+0x7c): CEffectResRef m_cSavedResRef (16-byte CResRef).
 * - this (+0x8c): int m_bSavedEnable (cached enable flag).
 * - this (+0x90): CEffectModel* m_pModel (vtable slot +0x88: SetOverlayTexture(const char*)).
 * - bEnable (int, [esp+0x34]): non-zero applies cResRef as the overlay texture; zero clears it to "".
 * - bSave (int, [esp+0x38]): non-zero persists cResRef and bEnable on the object.
 * - cResRef (16-byte CResRef passed by value, [esp+0x3c..+0x4b]): texture resource reference.
 * - nLayer (unsigned char, [esp+0x4c]): layer selector (0xfe handled locally).
 * 
 * Algorithm and Side Effects:
 * - If nLayer != 0xfe, forwards all arguments (including by-value 16-byte cResRef copy) directly to CBaseVisualEffect::SetLayerTexture (0x004ffa70) and returns its result.
 * - If nLayer == 0xfe: returns 0 if m_pModel is null. Otherwise, if bEnable != 0, converts cResRef into a 17-byte stack buffer via CResRef::GetResRefStr (0x00654e70) and calls m_pModel->SetOverlayTexture(szResRef); else calls m_pModel->SetOverlayTexture("").
 * - If bSave != 0, assigns m_cSavedResRef = cResRef via value-returning CResRef::operator= (0x00655020, 16-byte sret buffer) and sets m_bSavedEnable = bEnable. Returns 1.
 * 
 * Compiler Codegen Notes:
 * - Declaring char szResRef[17] (triggers /GS cookie at +0x24) alongside the 16-byte sret temporary for value-returning CResRef::operator= produces the exact 0x28-byte frame, three /GS-checked epilogues, and tail-merged virtual dispatch at +0x88 under MSVC 7.1 (/O2 /GS).
 */

struct CEffectResRef {
    char m_resRef[16];

    void GetResRefStr(char* szOut) const;
    CEffectResRef operator=(const CEffectResRef& rOther);
};

struct CEffectModel {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7C();
    virtual void Slot80();
    virtual void Slot84();
    virtual void SetOverlayTexture(const char* szName);
};

struct CBaseVisualEffect {
    int SetLayerTexture(int bEnable, int bSave, CEffectResRef cResRef, unsigned char nLayer);
};

struct CModelVisualEffect : public CBaseVisualEffect {
    unsigned char m_pad00[0x7c];
    CEffectResRef m_cSavedResRef; // +0x7c
    int m_bSavedEnable;           // +0x8c
    CEffectModel* m_pModel;       // +0x90

    int SetLayerTexture(int bEnable, int bSave, CEffectResRef cResRef, unsigned char nLayer);
};

int CModelVisualEffect::SetLayerTexture(int bEnable, int bSave, CEffectResRef cResRef, unsigned char nLayer)
{
    if (nLayer == 0xfe) {
        if (m_pModel == 0) {
            return 0;
        }
        char szResRef[17];
        if (bEnable != 0) {
            cResRef.GetResRefStr(szResRef);
            m_pModel->SetOverlayTexture(szResRef);
        } else {
            m_pModel->SetOverlayTexture("");
        }
        if (bSave != 0) {
            m_cSavedResRef = cResRef;
            m_bSavedEnable = bEnable;
        }
        return 1;
    }
    return CBaseVisualEffect::SetLayerTexture(bEnable, bSave, cResRef, nLayer);
}
