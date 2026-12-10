// Function: je_game_004aee00
// Address:  0x004aee00 (1808 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:35:25.165Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004aee00
/*
 * Notes:
 * Role & Subsystem:
 * CanSkipCurrentCutscene is a BioWare game-logic helper (BioWare_GameLogic.cpp) that determines whether the player is currently permitted to skip an active cutscene/dialog sequence, returning 1 if skipping is allowed and 0 if the active cutscene is on a hardcoded non-skippable story blacklist.
 * 
 * Parameters & Key Struct Layout:
 * - Takes no parameters (__cdecl) and reads the global CGameApplication* singleton g_pGameApp.
 * - CGameApplication::m_pWorldManager (+0xa0) points to CGameWorldManager, which stores the active cutscene/dialog controller CDialogObject* at +0x1e4 and an unsigned active cutscene queue count at +0x1ec.
 * - CDialogObject exposes a virtual IsPlaying() check at vtable offset +0x7c.
 * - CGameWorldManager::GetActiveModule() returns CWorldModule*, whose GetCurrentCutsceneResRef() returns a 16-byte CResRef by value (converted to a NUL-terminated C string via CResRef::GetResRefStr()).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes bCanSkip = 1 and checks whether g_pGameApp->GetWorld()->GetCutsceneCount() > 0 (unsigned comparison). If zero, returns 1 immediately without constructing sCutsceneName.
 * 2. Otherwise retrieves pCutscene (+0x1e4), default-constructs a local CExoString sCutsceneName, and verifies pCutscene != NULL && pCutscene->IsPlaying().
 * 3. Fetches the active module's current cutscene ResRef string, assigns it into sCutsceneName, and evaluates a 17-clause short-circuit logical OR chain calling CExoString::CompareNoCase against hardcoded story cutscene ResRefs (spanning chapters j01 through j08, including romance kiss scenes and the j08 Water Dragon good/evil endings; note that "j02_ac_sfintroa" appears twice at positions 3 and 5 in the original game logic).
 * 4. If any clause matches, sets bCanSkip = 0. Destroys any evaluated temporary CExoString instances and sCutsceneName before returning bCanSkip.
 * 
 * Edge Cases, Invariants & Compiler Codegen:
 * - Implicit const char* to const CExoString& conversion on each CompareNoCase call causes MSVC 7.1 (/O2 /EHsc) to allocate 17 distinct 12-byte temporary CExoString slots on the 0xe8-byte stack frame (reusing the 16-byte CResRef slot at esp+0xe0 for the first temporary), track constructed temporaries in a 17-bit bitmask in ebx (0x1..0x1ffff) with 18 SEH unwind states, and emit reverse bit-tested destructor chains for short-circuit cleanup.
 * - Using inline getters GetWorld() / GetCutsceneCount() / GetActiveCutscene() and splitting pModule = g_pGameApp->m_pWorldManager->GetActiveModule() reproduces the exact prologue scratch register phase (ecx/eax/edx) and post-call lea edx, [esp+0xe0] scheduling.
 */

struct CResRef {
    uint32_t m_aWords[4]; // 16 bytes
    const char* GetResRefStr();
};

struct CExoString {
    char* m_sString;          // +0x00
    uint32_t m_nBufferLength; // +0x04
    uint32_t m_nStringLength; // +0x08

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();

    CExoString& operator=(const char* szStr);
    int32_t CompareNoCase(const CExoString& sOther);
};

struct CDialogObject {
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual void VFunc14() {}
    virtual void VFunc18() {}
    virtual void VFunc1C() {}
    virtual void VFunc20() {}
    virtual void VFunc24() {}
    virtual void VFunc28() {}
    virtual void VFunc2C() {}
    virtual void VFunc30() {}
    virtual void VFunc34() {}
    virtual void VFunc38() {}
    virtual void VFunc3C() {}
    virtual void VFunc40() {}
    virtual void VFunc44() {}
    virtual void VFunc48() {}
    virtual void VFunc4C() {}
    virtual void VFunc50() {}
    virtual void VFunc54() {}
    virtual void VFunc58() {}
    virtual void VFunc5C() {}
    virtual void VFunc60() {}
    virtual void VFunc64() {}
    virtual void VFunc68() {}
    virtual void VFunc6C() {}
    virtual void VFunc70() {}
    virtual void VFunc74() {}
    virtual void VFunc78() {}
    virtual int32_t IsPlaying(); // +0x7c
};

struct CWorldModule {
    CResRef GetCurrentCutsceneResRef();
};

struct CGameWorldManager {
    unsigned char m_pad00[0x1e4];
    CDialogObject* m_pActiveCutscene; // +0x1e4
    unsigned char m_pad1E8[0x04];
    uint32_t m_nCutsceneQueueCount;   // +0x1ec

    CWorldModule* GetActiveModule();
    inline CDialogObject* GetActiveCutscene() { return m_pActiveCutscene; }
    inline uint32_t GetCutsceneCount() { return m_nCutsceneQueueCount; }
};

struct CGameApplication {
    unsigned char m_pad00[0xa0];
    CGameWorldManager* m_pWorldManager; // +0xa0

    inline CGameWorldManager* GetWorld() { return m_pWorldManager; }
};

extern CGameApplication* g_pGameApp;

int32_t __cdecl CanSkipCurrentCutscene() {
    int32_t bCanSkip = 1;
    if (g_pGameApp->GetWorld()->GetCutsceneCount() > 0) {
        CGameWorldManager* pWorld = g_pGameApp->GetWorld();
        CDialogObject* pCutscene = pWorld->GetActiveCutscene();
        CExoString sCutsceneName;
        if (pCutscene != 0 && pCutscene->IsPlaying()) {
            CWorldModule* pModule = g_pGameApp->m_pWorldManager->GetActiveModule();
            sCutsceneName = pModule->GetCurrentCutsceneResRef().GetResRefStr();
            if (sCutsceneName.CompareNoCase("j01_cut_trn_end") ||
                sCutsceneName.CompareNoCase("j02_ac_orphan") ||
                sCutsceneName.CompareNoCase("j02_ac_sfintroa") ||
                sCutsceneName.CompareNoCase("j02_ac_sfintroc") ||
                sCutsceneName.CompareNoCase("j02_ac_sfintroa") ||
                sCutsceneName.CompareNoCase("j03_ac_foxattack") ||
                sCutsceneName.CompareNoCase("j03_ac_momintro") ||
                sCutsceneName.CompareNoCase("j05_ac_li04") ||
                sCutsceneName.CompareNoCase("j05_ac_end01") ||
                sCutsceneName.CompareNoCase("j05_ac_end02") ||
                sCutsceneName.CompareNoCase("j07_ac_skykiss") ||
                sCutsceneName.CompareNoCase("j07_ac_silkkissn") ||
                sCutsceneName.CompareNoCase("j07_ac_dawnkissn") ||
                sCutsceneName.CompareNoCase("j07_ac_silkkissm") ||
                sCutsceneName.CompareNoCase("j07_ac_dawnkissm") ||
                sCutsceneName.CompareNoCase("j08_ac_wdgood") ||
                sCutsceneName.CompareNoCase("j08_ac_wdevil"))
            {
                bCanSkip = 0;
            }
        }
    }
    return bCanSkip;
}
