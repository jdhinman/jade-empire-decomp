// Function: je_game_006924b0
// Address:  0x006924b0 (1557 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:32:07.838Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006924b0
/*
 * Notes:
 * BioWare_GameLogic.cpp (`.\mgtimeline.cpp`) — CMGTimeLine::ReadTimeLine / ReadFromDataBuffer(int nSize, char* pBuffer) (VA 0x006924b0, 1557 bytes, 426 instructions). Parses an ASCII minigame timeline script buffer line by line into the fixed 400-entry event table `m_aEvents[400]` used by the dragonfly shooter minigame (`CMGTimeLine::Update`).
 * 
 * Calling convention & ABI: __thiscall with `this` (CMGTimeLine*) in ECX (saved in EBX and spilled to `[esp+0x24]`), 2 stack arguments (`nSize` at `[esp+0x1f9c]`, `pBuffer` at `[esp+0x1fa0]`) cleaned via `ret 0x8`. Allocates a 0x1f88-byte stack frame via `_chkstk` (`0x006b4be0`) protected by a VC7.1 `/GS` stack cookie at `[esp+0x1f94]` for stack buffers `szTokens[30][256]` (7680 B), `szLine[256]`, and `szErrorMsg[100]`.
 * 
 * Struct layouts & callees: `CMGTimeLine` stores `m_nNumEvents` (`int`) at +0x08 and `SMGTimeLineEvent m_aEvents[400]` (stride `0x64` = 100 bytes) starting at +0x0c. Each `SMGTimeLineEvent` contains `m_bTriggered` (`uint8_t`, +0x00), `m_fTime` (`float`, +0x04), `m_nDropType` (`int`, +0x08), `m_szCommand[6]` (+0x0c), `m_szSubType[17]` (+0x12), `m_anWaypoints[10]` (`int[10]`, +0x24), and `m_afParams[6]` (`float[6]`, +0x4c, addressed via loop cursor `esi = &m_aEvents[i].m_afParams[0]`). Callees include `ReadLineFromBuffer` (`0x006917c0`), `TokenizeLine` (`0x00691830`), `SafeStrCopy` (`0x005d5000`), `CMGTimeLine::PositionFromString` (`0x00691900`), `CMGTimeLine::PowerUpFromString`, `CExoDebug::AssertFail` (on `g_pExoBase->m_pDebug` at `+0x08`), and CRT `_stricmp` (`0x006b56cc`), `atof` (`0x006b2f83`), and `sprintf`.
 * 
 * Supported timeline commands & edge cases: Skips `#` comment lines and lines with 0 or 1 tokens. Recognizes commands `sss` (set scroll speed), `sch`, `sfph`, `eol` (end of level), `ebm`, `popup`, `spu` (spawn power-up), and `se` (spawn enemy, with subtypes `KAMIKAZE`, `WAYPOINT` with `C`/non-`C` curve flag and variable-length waypoint list, `TURRET`, `ENDBOSS`, `SPIRITBOSS`, `MINE`). Asserts at line `0xeb` (235) if `nEventCount >= 400` and at line `0x1a1` (417) on any unrecognized non-empty command, saving `m_nNumEvents = nEventCount` before exiting.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen note: Placing `if (bDone) { m_nNumEvents = nEventCount; }` inside the `do { ... } while (!bDone);` loop and exiting both error paths via `m_nNumEvents = nEventCount; break;` leaves the post-loop block empty so VC7.1 locates the shared epilogue at L419 immediately after Exit 3 (`mov eax, [esp+0x20]; mov [ebx+8], eax`). Because Exit 3 stores `eax` while Exits 1 and 2 store `edi`, VC7.1 does not cross-jump Exits 1/2 into L418, emitting all three distinct `mov [ebx+8], reg` stores for a 426/426 (100%) match.
 */

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" int __cdecl _stricmp(const char* s1, const char* s2);

extern void SafeStrCopy(char* dst, const char* src, int maxLen);
extern bool ReadLineFromBuffer(int* pOffset, char* pBuffer, int nSize, char* pOutLine);
extern int TokenizeLine(char* pLine, char (*pTokens)[256]);

struct CExoDebug {
    void AssertFail(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SMGTimeLineEvent {
    unsigned char m_bTriggered;   // +0x00 (esi - 0x4c)
    unsigned char m_pad01[3];
    float m_fTime;                // +0x04 (esi - 0x48)
    int m_nDropType;              // +0x08 (esi - 0x44)
    char m_szCommand[6];          // +0x0c (esi - 0x40)
    char m_szSubType[17];         // +0x12 (esi - 0x3a)
    unsigned char m_pad23;
    int m_anWaypoints[10];        // +0x24 (esi - 0x28)
    float m_afParams[6];          // +0x4c (esi + 0x00)
};

class CMGTimeLine {
public:
    unsigned char m_pad00[0x8];
    int m_nNumEvents;                 // +0x08
    SMGTimeLineEvent m_aEvents[400];  // +0x0c

    int LookupWaypointIndex(char* szName);
    int LookupPowerupType(char* szName);
    void ReadTimeLine(int nSize, char* pBuffer);
};

void CMGTimeLine::ReadTimeLine(int nSize, char* pBuffer) {
    char szTokens[30][256];
    char szLine[256];
    char szErrorMsg[100];
    int nFileOffset = 0;
    int nEventCount = 0;
    int nLineNum = 0;
    bool bDone;

    do {
        bDone = !ReadLineFromBuffer(&nFileOffset, pBuffer, nSize, szLine);
        nLineNum++;
        int nTokens = TokenizeLine(szLine, szTokens);

        if (nEventCount >= 400) {
            g_pExoBase->m_pDebug->AssertFail(0xeb, ".\\mgtimeline.cpp", "Too many time line events to fit in event table");
            m_nNumEvents = nEventCount;
            break;
        }

        if (szLine[0] != '#' && nTokens != 0 && nTokens != 1) {
            SMGTimeLineEvent* pEvt = &m_aEvents[nEventCount];
            pEvt->m_fTime = (float)atof(szTokens[0]);
            SafeStrCopy(pEvt->m_szCommand, szTokens[1], 6);

            if (_stricmp(pEvt->m_szCommand, "sss") == 0) {
                pEvt->m_afParams[0] = (float)atof(szTokens[2]);
                pEvt->m_bTriggered = 0;
            } else if (_stricmp(pEvt->m_szCommand, "sch") == 0) {
                pEvt->m_afParams[0] = (float)atof(szTokens[2]);
                pEvt->m_bTriggered = 0;
            } else if (_stricmp(pEvt->m_szCommand, "sfph") == 0) {
                pEvt->m_afParams[0] = (float)atof(szTokens[2]);
                pEvt->m_bTriggered = 0;
            } else if (_stricmp(pEvt->m_szCommand, "eol") == 0) {
                pEvt->m_bTriggered = 0;
            } else if (_stricmp(pEvt->m_szCommand, "ebm") == 0) {
                pEvt->m_afParams[0] = (float)atof(szTokens[2]);
                pEvt->m_bTriggered = 0;
            } else if (_stricmp(pEvt->m_szCommand, "popup") == 0) {
                pEvt->m_afParams[0] = (float)atof(szTokens[2]);
                pEvt->m_afParams[1] = (float)atof(szTokens[3]);
                pEvt->m_afParams[2] = (float)atof(szTokens[4]);
                SafeStrCopy(pEvt->m_szSubType, szTokens[5], 17);
                pEvt->m_bTriggered = 0;
            } else if (_stricmp(pEvt->m_szCommand, "se") == 0) {
                SafeStrCopy(pEvt->m_szSubType, szTokens[2], 17);
                pEvt->m_afParams[0] = (float)atof(szTokens[3]);

                if (_stricmp(pEvt->m_szSubType, "KAMIKAZE") == 0) {
                    pEvt->m_afParams[1] = (float)LookupWaypointIndex(szTokens[4]);
                    pEvt->m_afParams[2] = (float)atof(szTokens[5]);
                    pEvt->m_afParams[3] = (float)atof(szTokens[6]);
                    if (nTokens > 7) {
                        pEvt->m_nDropType = LookupPowerupType(szTokens[7]);
                    }
                    pEvt->m_bTriggered = 0;
                } else if (_stricmp(pEvt->m_szSubType, "WAYPOINT") == 0) {
                    if (_stricmp(szTokens[4], "C") == 0) {
                        pEvt->m_afParams[2] = 0.0f;
                    } else {
                        pEvt->m_afParams[2] = 1.0f;
                    }
                    pEvt->m_afParams[1] = (float)atof(szTokens[5]);
                    int i;
                    for (i = 0; i < (int)pEvt->m_afParams[1]; i++) {
                        pEvt->m_anWaypoints[i] = LookupWaypointIndex(szTokens[6 + i]);
                    }
                    pEvt->m_afParams[5] = (float)atof(szTokens[6 + i]);
                    if (nTokens > 7 + i) {
                        pEvt->m_nDropType = LookupPowerupType(szTokens[7 + i]);
                    }
                    pEvt->m_bTriggered = 0;
                } else if (_stricmp(pEvt->m_szSubType, "TURRET") == 0) {
                    pEvt->m_afParams[1] = (float)atof(szTokens[4]);
                    pEvt->m_afParams[2] = (float)atof(szTokens[5]);
                    pEvt->m_afParams[3] = (float)atof(szTokens[6]);
                    pEvt->m_afParams[4] = (float)atof(szTokens[7]);
                    pEvt->m_bTriggered = 0;
                } else if (_stricmp(pEvt->m_szSubType, "ENDBOSS") == 0) {
                    pEvt->m_afParams[1] = (float)LookupWaypointIndex(szTokens[4]);
                    pEvt->m_afParams[2] = (float)LookupWaypointIndex(szTokens[5]);
                    pEvt->m_afParams[3] = (float)atof(szTokens[6]);
                    if (nTokens > 7) {
                        pEvt->m_nDropType = LookupPowerupType(szTokens[7]);
                    }
                    pEvt->m_bTriggered = 0;
                } else if (_stricmp(pEvt->m_szSubType, "SPIRITBOSS") == 0) {
                    pEvt->m_afParams[1] = (float)LookupWaypointIndex(szTokens[4]);
                    pEvt->m_afParams[2] = (float)LookupWaypointIndex(szTokens[5]);
                    pEvt->m_afParams[3] = (float)atof(szTokens[6]);
                    if (nTokens > 7) {
                        pEvt->m_nDropType = LookupPowerupType(szTokens[7]);
                    }
                    pEvt->m_bTriggered = 0;
                } else if (_stricmp(pEvt->m_szSubType, "MINE") == 0) {
                    pEvt->m_afParams[1] = (float)atof(szTokens[4]);
                    if (nTokens > 5) {
                        pEvt->m_nDropType = LookupPowerupType(szTokens[5]);
                    }
                    pEvt->m_bTriggered = 0;
                } else {
                    pEvt->m_bTriggered = 0;
                }
            } else if (_stricmp(pEvt->m_szCommand, "spu") == 0) {
                pEvt->m_afParams[1] = (float)atof(szTokens[2]);
                pEvt->m_nDropType = LookupPowerupType(szTokens[3]);
                pEvt->m_bTriggered = 0;
            } else if (_stricmp(pEvt->m_szCommand, "") != 0) {
                sprintf(szErrorMsg, "CMiniGame::ReadTimeLine - Error reading line %d", nLineNum);
                g_pExoBase->m_pDebug->AssertFail(0x1a1, ".\\mgtimeline.cpp", szErrorMsg);
                m_nNumEvents = nEventCount;
                break;
            }

            nEventCount++;
        }
        if (bDone) {
            m_nNumEvents = nEventCount;
        }
    } while (!bDone);
}
