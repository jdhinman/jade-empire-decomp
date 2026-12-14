// Function: je_game_00474ca0
// Address:  0x00474ca0 (237 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:34.659Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474ca0
/*
 * Notes:
 * CFacialAnimTable::SetChannelName copies a channel name string (if under 24 bytes and within bounds) into the table's 24-byte-stride name array and records the channel index for well-known directional/auto channel prefixes ("auto", "left", "right", "up", "down").
 * 
 * Subsystem & Parameters:
 * - Part of the gameplay / facial or directional animation table subsystem (CFacialAnimTable, __thiscall, cleans 8 bytes via ret 0x8).
 * - Takes int nIndex and const char* szName; returns int (1 if the name was copied into m_pChannelNames[nIndex], 0 otherwise).
 * 
 * Key Struct Layout & Offsets:
 * - +0x08: int m_nChannelCount (upper bound for nIndex).
 * - +0x14: char (*m_pChannelNames)[24] (24-byte fixed-stride name array).
 * - +0x24..+0x34: cached channel indices m_nAutoIndex (+0x24), m_nLeftIndex (+0x28), m_nRightIndex (+0x2C), m_nUpIndex (+0x30), m_nDownIndex (+0x34).
 * 
 * Algorithm & Side Effects:
 * - Checks nIndex >= 0 && nIndex < m_nChannelCount && strlen(szName) < 24; if true, copies strlen(szName) bytes into m_pChannelNames[nIndex] via strncpy and sets bSuccess = 1, else sets bSuccess = 0.
 * - Independently compares szName against "auto" (4), "left" (4), "right" (5), "up" (2), and "down" (4) via strncmp, storing nIndex into the matching cached index field and returning bSuccess.
 * 
 * Compiler Codegen Notes:
 * - Leaving bSuccess uninitialized until the if/else branches (bSuccess = 1 vs bSuccess = 0) prevents early register allocation of bSuccess in ebx, causing MSVC 7.1 (/O2) to color this=ebx, nIndex=edi, and bSuccess=esi and match all 102 instructions identically.
 */

#include <string.h>

class CFacialAnimTable {
public:
    unsigned char m_pad00[0x8];
    int m_nChannelCount;
    unsigned char m_pad0C[0x8];
    char (*m_pChannelNames)[24];
    unsigned char m_pad18[0xC];
    int m_nAutoIndex;
    int m_nLeftIndex;
    int m_nRightIndex;
    int m_nUpIndex;
    int m_nDownIndex;

    int SetChannelName(int nIndex, const char* szName);
};

int CFacialAnimTable::SetChannelName(int nIndex, const char* szName)
{
    int bSuccess;
    if (nIndex >= 0 && nIndex < m_nChannelCount)
    {
        size_t nLen = strlen(szName);
        if (nLen < 24)
        {
            strncpy(m_pChannelNames[nIndex], szName, nLen);
            bSuccess = 1;
        }
        else
        {
            bSuccess = 0;
        }
    }
    else
    {
        bSuccess = 0;
    }

    if (strncmp(szName, "auto", 4) == 0)
    {
        m_nAutoIndex = nIndex;
    }
    else if (strncmp(szName, "left", 4) == 0)
    {
        m_nLeftIndex = nIndex;
    }
    else if (strncmp(szName, "right", 5) == 0)
    {
        m_nRightIndex = nIndex;
    }
    else if (strncmp(szName, "up", 2) == 0)
    {
        m_nUpIndex = nIndex;
    }
    else if (strncmp(szName, "down", 4) == 0)
    {
        m_nDownIndex = nIndex;
    }

    return bSuccess;
}
