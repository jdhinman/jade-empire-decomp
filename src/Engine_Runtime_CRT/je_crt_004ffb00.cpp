// Function: je_crt_004ffb00
// Address:  0x004ffb00 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:27:23.999Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ffb00
/*
 * Notes:
 * CPortraitSlot::ApplyResRef pushes the slot's current 16-character CResRef name (or an empty string when disabled) into the target interface pointer stored at offset +0x40. If m_pTarget is null, it returns 0 immediately. When m_bUseResRef (+0x24) is non-zero, it formats the embedded CResRef at +0x14 into a null-terminated 17-byte local char buffer via GetResRefStr and passes that buffer to m_pTarget->SetPortraitName (vtable slot +0x88); otherwise it passes an empty string literal to the same virtual method, then returns 1. Because szResRef is a stack-allocated char array exceeding the /GS threshold, MSVC 7.1 allocates a 0x18-byte frame containing the 17-byte buffer (rounded to 20 bytes) and the 4-byte security cookie validated via __security_check_cookie on both return paths, while tail-merging the virtual dispatch.
 */

struct CResRef {
    char m_szResRef[16];

    void GetResRefStr(char* pOutBuffer);
};

struct CPortraitTarget {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void SetPortraitName(const char* pName) = 0;
};

struct CPortraitSlot {
    unsigned int m_pad00[5];
    CResRef m_cResRef;
    int m_bUseResRef;
    unsigned int m_pad28[6];
    CPortraitTarget* m_pTarget;

    int ApplyResRef();
};

int CPortraitSlot::ApplyResRef() {
    char szResRef[17];
    if (m_pTarget == 0) {
        return 0;
    }
    if (m_bUseResRef != 0) {
        m_cResRef.GetResRefStr(szResRef);
        m_pTarget->SetPortraitName(szResRef);
    } else {
        m_pTarget->SetPortraitName("");
    }
    return 1;
}
