// Function: je_anim_004ff410
// Address:  0x004ff410 (240 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:38:25.895Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ff410
/*
 * Notes:
 * CAnimController::PlayAnim (0x004ff410, 240 bytes) plays an animation on the model object stored at offset +0x40 (m_pModel40). It constructs a 12-byte CExoString sAnim initialized to a default animation name (EH state 0), and if bAlt (arg 6) is non-zero it replaces sAnim via CExoString::operator=(const char*) (0x006537b0). If m_pModel40 is null it destroys sAnim and returns 0. Otherwise, when both a0 and a1 are non-zero it invokes the virtual PlayBlend method at vtable +0x1a4 passing (sAnim.CStr(), a0, a1, a2, a3, a4, 6); if either a0 or a1 is zero it falls back to the virtual PlaySimple method at vtable +0x1a0 passing only sAnim.CStr(). On success it destroys sAnim and returns 1. Modders overriding animation playback can hook vtable +0x1a0/+0x1a4 or toggle bAlt to switch between base and alternate animation names.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString(const char* szVal);
    ~CExoString();
    CExoString& operator=(const char* szVal);
    const char* CStr();
};

struct CModelObj {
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
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87();
    virtual void V88(); virtual void V89(); virtual void V90(); virtual void V91();
    virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95();
    virtual void V96(); virtual void V97(); virtual void V98(); virtual void V99();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103();
    virtual void PlaySimple(const char* szAnim);
    virtual void PlayBlend(const char* szAnim, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t nMode);
};

struct CAnimController {
    char m_pad0[0x40];
    CModelObj* m_pModel40;

    int32_t PlayAnim(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t bAlt);
};

int32_t CAnimController::PlayAnim(int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t bAlt) {
    CExoString sAnim("base");
    if (bAlt != 0) {
        sAnim = "alt";
    }
    if (m_pModel40 != 0) {
        if (a0 != 0 && a1 != 0) {
            m_pModel40->PlayBlend(sAnim.CStr(), a0, a1, a2, a3, a4, 6);
        } else {
            m_pModel40->PlaySimple(sAnim.CStr());
        }
        return 1;
    }
    return 0;
}
