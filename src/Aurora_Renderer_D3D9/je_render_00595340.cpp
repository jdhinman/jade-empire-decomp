// Function: je_render_00595340
// Address:  0x00595340 (365 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:28:52.434Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00595340
/*
 * Notes:
 * CAurGamepad::LoadButtonMappings matches a detected gamepad device name against the 16 built-in controller profiles, loads per-action button overrides from INI configuration, and populates the 20-entry runtime button mapping table.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CAurGamepad*`, in `ecx`/`ebx`): holds `m_bInitialized` at `+0x1cc`, `char m_szDeviceName[260]` at `+0x1d0`, and `int m_anButtonMap[20]` at `+0x2d4`.
 * - `szControllerName` (`const char*`): DirectInput controller product name used both to select a default profile and as the INI section name.
 * - Globals: `g_nControllerProfileIndex` (`0x75d03c`), `g_aControllerProfiles[16]` (`0x703668`, stride `0x154` = `char[260]` + `int[20]`), `g_bSpecialController` (`0x76d738`), `g_aszActionNames[20]` (`0x75c2e0`), `g_aszButtonNames[44]` (`0x75c330`), and `g_anButtonCodes[44]` (`0x75c3e0`).
 * 
 * Algorithm & Side Effects:
 * Resets `g_nControllerProfileIndex = 0` and scans the 16 profiles using `_stricmp`, breaking on match. Sets `g_bSpecialController = true` for profiles `11` or `12`, then copies `szControllerName` into `m_szDeviceName`. For each of the 20 actions, maps the profile default button code via `FindButtonIndex` to a default button name, reads the INI string via 5-arg `AurGetIniString`, and if not `"-"`, searches the 44 button names with `sprintf(szBuf, "%s", ...)` + `_stricmp`, assigning `g_anButtonCodes[k]` on match or `-1` otherwise. Finally sets `m_bInitialized = 1` and invokes `ApplyButtonMappings()`.
 * 
 * Codegen Notes:
 * Tracking match state via `bool bFound` with `char szBuf[128]` (`/GS` cookie at `[esp+0x94]`) reproduces all 105 instructions at 100%.
 */

#include <string.h>
#include <stdio.h>

extern "C" {
    int _stricmp(const char* s1, const char* s2);
    const char* AurGetIniString(const char* szSection, const char* szKey, const char* szDefault, int nArg4, int nArg5);
}

struct SControllerProfile {
    char m_szName[260];
    int m_aDefaultButtons[20];
};

extern int g_nControllerProfileIndex;
extern SControllerProfile g_aControllerProfiles[16];
extern bool g_bSpecialController;
extern const char* g_aszActionNames[20];
extern const char* g_aszButtonNames[44];
extern int g_anButtonCodes[44];

class CAurGamepad {
public:
    int m_nPad0[115];
    int m_bInitialized;
    char m_szDeviceName[260];
    int m_anButtonMap[20];

    int FindButtonIndex(int nButtonCode);
    void ApplyButtonMappings();
    void LoadButtonMappings(const char* szControllerName);
};

void CAurGamepad::LoadButtonMappings(const char* szControllerName) {
    char szBuf[128];

    g_nControllerProfileIndex = 0;
    for (int i = 0; i < 16; ++i) {
        if (_stricmp(g_aControllerProfiles[i].m_szName, szControllerName) == 0) {
            g_nControllerProfileIndex = i;
            break;
        }
    }

    if (g_nControllerProfileIndex == 11 || g_nControllerProfileIndex == 12) {
        g_bSpecialController = true;
    }

    strcpy(m_szDeviceName, szControllerName);

    for (int nAction = 0; nAction < 20; ++nAction) {
        const char* szMapped = AurGetIniString(
            szControllerName,
            g_aszActionNames[nAction],
            g_aszButtonNames[FindButtonIndex(g_aControllerProfiles[g_nControllerProfileIndex].m_aDefaultButtons[nAction])],
            0,
            0);

        bool bFound = false;
        if (_stricmp(szMapped, "-") != 0) {
            for (unsigned int k = 0; k < 44; ++k) {
                sprintf(szBuf, "%s", g_aszButtonNames[k]);
                if (_stricmp(szMapped, szBuf) == 0) {
                    m_anButtonMap[nAction] = g_anButtonCodes[k];
                    bFound = true;
                    break;
                }
            }
        }
        if (!bFound) {
            m_anButtonMap[nAction] = -1;
        }
    }

    m_bInitialized = 1;
    ApplyButtonMappings();
}
