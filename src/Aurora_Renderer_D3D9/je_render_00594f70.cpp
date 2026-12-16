// Function: je_render_00594f70
// Address:  0x00594f70 (971 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:08:18.971Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594f70
/*
 * Notes:
 * Jade Empire: Special Edition PC input configuration loader CInputOptions::LoadFromIni (VA 0x00594f70, 971 bytes, 265 instructions, Aurora_Renderer_D3D9 / PC input subsystem, called from 0x004a3a40). Initializes the runtime keyboard/mouse action binding table, control preset name array, and 7 clamped input option sliders from the user INI file.
 * 
 * Calling Convention & Stack Frame:
 * - __thiscall on CInputOptions* (this in ECX, 0 stack args, plain ret). Allocates a 0xB8-byte stack frame with VC7.1 /GS security cookie ([esp+0xc4]) and C++ SEH unwind handler (fs:0x0, EH state slot [esp+0xd0]/[esp+0xe0]). Saves EBX, EBP, ESI, EDI; caches this at [esp+0x14], bShift at [esp+0x13], nAction at [esp+0x1c], nCol*4 at [esp+0x20], szKeyBuf[80] at [esp+0x74], and five 16-byte CTlkStringLocal temporaries across [esp+0x24..0x73].
 * 
 * Struct Layouts, Globals & Callees:
 * - CInputOptions: int m_nKeyBindings[36][3] (+0x00, 0x1B0 bytes zeroed via rep stosd), int m_nOptions[7] (+0x1B0), char m_szPresetNames[44][260] (+0x5F0, 0x104-byte stride), ApplyOptions() (0x005a1a50? tail call at L250).
 * - Globals: g_pExoBase->m_pTlkTable (+0x10) with CTlkTable::m_bFlag0C (+0x0C) and Fetch (0x0065a180); g_pszPresetNames[44], g_nDefaultKeyBindings[36][3], g_nActionStrRefs[36][3], g_nKeyNameStrRefs[256], g_pszBindingSections[3], and SInputOptionDef g_OptionDefs[7] ({m_nStrRef, m_nDefault, m_nMin, m_nMax}).
 * - Callees: CExoStringLocal ctor (0x00653480), dtor (0x005a1a50), CStr() (0x00653f10), GetIniString (0x00597f60), GetIniInt (0x00597fd0), _strnicmp, strtok (0x006b461d), _stricmp (0x006b56cc).
 * 
 * Algorithm & Edge Cases:
 * - Zeroes m_nKeyBindings and copies 44 preset names. For binding columns 1..2 and actions 0..35, loads default binding, queries INI using localized action/default strings, strips optional "SHIFT+" prefix via strtok (clearing binding if no token follows '+'), scans all 256 localized key names via _stricmp, rejects duplicate non-shift bindings against earlier actions across columns 1..2, and clears binding if loop exits at nKey == 255. Then reads and clamps all 7 "InputOptions" integers into [m_nMin, m_nMax] and calls ApplyOptions().
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * - Replacing goto with a structured bool bDup loop-break produces the exact loop back-edge reloads of ebp=this (L38, L42), freeing EBP after the binding loop so MSVC hoists EH state immediate 7 into EBP (mov ebp, 0x7 at L209) across the InputOptions loop.
 * - The compile-time-disabled if (false) PC-port gamepad block with 3 nested CTlkStringLocal objects plus a FetchSimple call causes c1xx to emit 3 dead unwind states (0->-1, 1->0, 2->1) while c2.dll eliminates all dead code and stack storage, shifting the 5 live EH states to exact target indices 3, 4, 5, 6, 7 (matching all 265 instructions 100.00%).
 */

#include "je_common.h"

extern "C" char* strcpy(char* szDst, const char* szSrc);
extern "C" void* memset(void* pDst, int nVal, unsigned int nBytes);
extern "C" int _strnicmp(const char* szA, const char* szB, unsigned int nCount);
extern "C" int _stricmp(const char* szA, const char* szB);
extern "C" char* strtok(char* szStr, const char* szDelim);

class CExoStringLocal {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoStringLocal();
    ~CExoStringLocal();
    const char* CStr() const;
};

class CTlkStringLocal : public CExoStringLocal {
public:
    int m_nExtra;
};

class CTlkTable {
public:
    int m_nPad00[3];
    unsigned char m_bFlag0C;

    void Fetch(int nStrRef, CTlkStringLocal* pOut, int bFlagA, int bFlagB);
    void FetchSimple(int nStrRef, CTlkStringLocal* pOut, int bFlagA) { m_bFlag0C = 0; Fetch(nStrRef, pOut, bFlagA, 1); }
};

class CExoBaseLocal {
public:
    int m_nPad00[4];
    CTlkTable* m_pTlkTable;
    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CExoBaseLocal* g_pExoBase;

struct SInputOptionDef {
    int m_nStrRef;
    int m_nDefault;
    int m_nMin;
    int m_nMax;
};

extern const char* g_pszPresetNames[44];
extern int g_nDefaultKeyBindings[36][3];
extern int g_nActionStrRefs[36][3];
extern int g_nKeyNameStrRefs[256];
extern const char* g_pszBindingSections[3];
extern SInputOptionDef g_OptionDefs[7];

extern "C" char* GetIniString(const char* szSection, const char* szKey, const char* szDefault, int a, int b);
extern "C" int GetIniInt(const char* szSection, const char* szKey, int nDefault, int a, int b);

class CInputOptions {
public:
    int m_nKeyBindings[36][3];
    int m_nOptions[7];
    int m_nPad1CC[265];
    char m_szPresetNames[44][260];

    void ApplyOptions();
    void LoadFromIni();
};

void CInputOptions::LoadFromIni() {
    memset(m_nKeyBindings, 0, sizeof(m_nKeyBindings));

    for (int i = 0; i < 44; i++) {
        strcpy(m_szPresetNames[i], g_pszPresetNames[i]);
    }

    if (false) {
        CTlkStringLocal sUnusedGamepad;
        CTlkStringLocal sGamepadAction;
        CTlkStringLocal sGamepadDefault;
        g_pExoBase->GetTlkTable()->FetchSimple(0, &sGamepadDefault, 1);
    }

    for (int nCol = 1; nCol < 3; nCol++) {
        for (int nAction = 0; nAction < 36; nAction++) {
            m_nKeyBindings[nAction][nCol] = g_nDefaultKeyBindings[nAction][nCol];
            bool bShift = false;

            char* szKeyName;
            {
                CTlkStringLocal sUnused;
                CTlkStringLocal sActionName;
                g_pExoBase->GetTlkTable()->FetchSimple(g_nActionStrRefs[nAction][nCol], &sActionName, 1);

                CTlkStringLocal sDefaultName;
                g_pExoBase->GetTlkTable()->FetchSimple(g_nKeyNameStrRefs[g_nDefaultKeyBindings[nAction][nCol]], &sDefaultName, 1);

                szKeyName = GetIniString(g_pszBindingSections[nCol], sActionName.CStr(), sDefaultName.CStr(), 0, 0);
            }

            char szKeyBuf[80];
            if (_strnicmp("SHIFT", szKeyName, 5) == 0) {
                bShift = true;
                char szDelim[] = "+";
                strtok(szKeyName, szDelim);
                char* szTok = strtok(0, szDelim);
                if (szTok != 0) {
                    strcpy(szKeyBuf, szTok);
                    szKeyName = szKeyBuf;
                } else {
                    m_nKeyBindings[nAction][nCol] = 0;
                    szKeyName = 0;
                }
            }

            int nKey;
            for (nKey = 0; nKey < 256; nKey++) {
                CTlkStringLocal sCandidate;
                g_pExoBase->GetTlkTable()->FetchSimple(g_nKeyNameStrRefs[nKey], &sCandidate, 1);

                if (szKeyName != 0 && _stricmp(sCandidate.CStr(), szKeyName) == 0) {
                    bool bDup = false;
                    for (int c = 1; c < 3; c++) {
                        for (int r = 0; r < nAction; r++) {
                            if (m_nKeyBindings[r][c] == nKey && !bShift) {
                                bDup = true;
                                break;
                            }
                        }
                        if (bDup) break;
                    }
                    if (bDup) {
                        m_nKeyBindings[nAction][nCol] = 0;
                    } else {
                        m_nKeyBindings[nAction][nCol] = nKey;
                    }
                    break;
                }
            }
            if (nKey == 255) {
                m_nKeyBindings[nAction][nCol] = 0;
            }
        }
    }

    for (int i = 0; i < 7; i++) {
        CTlkStringLocal sOptName;
        g_pExoBase->GetTlkTable()->FetchSimple(g_OptionDefs[i].m_nStrRef, &sOptName, 0);

        int nVal = GetIniInt("InputOptions", sOptName.CStr(), g_OptionDefs[i].m_nDefault, 0, 0);
        m_nOptions[i] = nVal;
        if (nVal < g_OptionDefs[i].m_nMin) {
            nVal = g_OptionDefs[i].m_nMin;
        } else if (nVal > g_OptionDefs[i].m_nMax) {
            nVal = g_OptionDefs[i].m_nMax;
        }
        m_nOptions[i] = nVal;
    }

    ApplyOptions();
}
