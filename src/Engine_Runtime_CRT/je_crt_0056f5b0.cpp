// Function: je_crt_0056f5b0
// Address:  0x0056f5b0 (249 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:08:58.032Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056f5b0
/*
 * Notes:
 * Function at 0x0056f5b0 applies saved audio option volumes to the live sound manager. It reads three integer percentages from the options object at g_pApp+0xb8 offsets +0x9c, +0x90, and +0x94, converts each to float with the unsigned correction for values above 0x7fffffff, multiplies by 0.01, and calls the dialog, music, and effects volume setters. It then plays UI sounds 9 and 7 through the GUI at +0xb4. If the GUI field at +0x88 is zero, it tail-calls another GUI method with arguments 8 and 0. The two stack arguments are unused except for ret 8.
 */

#include "je_common.h"

struct COptions {
    uint8_t pad00[0x90];
    unsigned int m_nMusic;
    unsigned int m_nFx;
    uint8_t pad98[0x9c - 0x98];
    unsigned int m_nDialog;
};

struct CGui {
    uint8_t pad00[0x88];
    int m_nFlag;
    void PlayUiSound(int n);
    void Tail(int a, int b);
};

struct CSound {
    void SetDialog(float f);
    void SetMusic(float f);
    void SetFx(float f);
};

struct CApp {
    uint8_t pad00[0xb4];
    CGui* m_pGui;
    COptions* m_pOptions;
};

extern CApp* g_pApp;
extern CSound* g_pSound;

static float UIntToVol(unsigned int n) {
    return (float)n * 0.01f;
}

class CApply {
public:
    void sub_0056f5b0(int a, int b);
};

void CApply::sub_0056f5b0(int a, int b) {
    g_pSound->SetDialog(UIntToVol(g_pApp->m_pOptions->m_nDialog));
    g_pSound->SetMusic(UIntToVol(g_pApp->m_pOptions->m_nMusic));
    g_pSound->SetFx(UIntToVol(g_pApp->m_pOptions->m_nFx));
    g_pApp->m_pGui->PlayUiSound(9);
    g_pApp->m_pGui->PlayUiSound(7);
    if (g_pApp->m_pGui->m_nFlag == 0) {
        g_pApp->m_pGui->Tail(8, 0);
    }
}
