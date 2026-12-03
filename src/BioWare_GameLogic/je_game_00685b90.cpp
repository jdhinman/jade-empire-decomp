// Function: je_game_00685b90
// Address:  0x00685b90 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T16:41:41.212Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00685b90
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall deactivation routine (VA 0x00685B90, 101 bytes, 0 stack arguments, called by je_game_00687650) on a small binding object. Layout used: +0x04 int32 active flag, +0x10 pointer to a controller interface (36+ virtual slots), +0x24 byte release flag, +0x2c pointer to an owned interface (slot 0 takes one int32). Behaviour: if the object is active, the flag is cleared and a non-null controller is told about mode 0 / state 3 through vtable slot 0x8c (two int32 arguments pushed right to left, callee cleans). Independently, if the release flag is set and the global engine-state pointer is non-null with its +0x444 flag set, the controller is released through slot 0 with argument 1 and the pointer is nulled; the controller is tested again before this release because the notify call could have changed it. Finally a non-null owned object is released through its slot 0 with argument 1 and nulled. The routine returns nothing and keeps this in ESI. Under MSVC .NET 2003 the compare-with-zero forms (cmp BYTE PTR [esi+0x24],0x0 and cmp DWORD PTR [eax+0x444],0x0) are produced by the /G7 Pentium 4 tuning pass, which the verifier applies as its automatic second compile; the default /G6 pass emits mov+test instead. Modders who replace the controller interface must keep slot 0 and slot 0x8c at these positions, since both are called from here.
 */

// Controller interface owned by CControllerBinding: slot 0 is the release
// call used below, slot 0x8c is the mode notification.
struct CController {
    virtual void vfn_00(int32_t nWhy);
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c(int32_t nMode, int32_t nState);
};

struct COwned {
    virtual void vfn_00(int32_t nWhy);
};

struct CEngineState {
    uint8_t m_pad000[0x444];
    int32_t m_nFlag444;
};

extern CEngineState* g_pEngineState;

class CControllerBinding {
public:
    void Deactivate();

    uint8_t m_pad000[4];
    int32_t m_nActive;
    uint8_t m_pad08[8];
    CController* m_pController;
    uint8_t m_pad14[0x10];
    bool m_bReleaseOwned;
    uint8_t m_pad25[7];
    COwned* m_pOwned;
};

void CControllerBinding::Deactivate()
{
    if (m_nActive != 0) {
        m_nActive = 0;
        if (m_pController != 0) {
            m_pController->vfn_8c(0, 3);
        }
    }
    if (m_bReleaseOwned != 0) {
        if (g_pEngineState != 0 && g_pEngineState->m_nFlag444 != 0 && m_pController != 0) {
            m_pController->vfn_00(1);
            m_pController = 0;
        }
        if (m_pOwned != 0) {
            m_pOwned->vfn_00(1);
            m_pOwned = 0;
        }
    }
}
