// Function: je_crt_004734f0
// Address:  0x004734f0 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:53:50.192Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004734f0
/*
 * Notes:
 * CGameSession::IsInactive checks whether the global application object currently has no active session pointer (m_pActiveSession == NULL).
 * 
 * Parameters and key globals/fields:
 * - g_pGameApp (0x76c924): global pointer to the primary CGameApp singleton.
 * - g_pGameApp+0x38 (m_pActiveSession): pointer to the active game session or module state.
 * 
 * Algorithm and side effects:
 * Loads g_pGameApp into ecx, zeroes eax, compares [ecx+0x38] against 0, and sets al to 1 if equal (0 otherwise). Read-only with no side effects; assumes g_pGameApp is initialized.
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy to five branchless instructions (mov ecx,g_pGameApp; xor eax,eax; cmp [ecx+0x38],eax; sete al; ret), totaling 15 bytes.
 */

struct CGameApp {
    unsigned char m_pad00[0x38];
    void* m_pActiveSession;
};

extern CGameApp* g_pGameApp;

struct CGameSession {
    int IsInactive();
};

int CGameSession::IsInactive() {
    return g_pGameApp->m_pActiveSession == 0;
}
