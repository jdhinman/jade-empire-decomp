// Function: je_crt_0065d4f0
// Address:  0x0065d4f0 (414 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:31:37.730Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065d4f0
/*
 * Notes:
 * Validates and optionally creates an engine alias directory on disk (`EnsureAliasFolder`, `0x0065d4f0`), displaying a fatal error dialog and terminating if a required subfolder is missing.
 * 
 * Parameters & Calling Convention:
 * - Custom MSVC 7.1 internal register ABI (`static __declspec(noinline)`): `bool bIsAbsolute` passed in `CL`, `CAliasFolderName* pFolder` and `bool bCreateIfMissing` passed on the stack.
 * - Local buffers: `char szPath[260]` (`MAX_PATH`) and `char szError[128]` (`sub esp, 0x188`) protected by a `/GS` stack security cookie.
 * 
 * Algorithm & Side Effects:
 * 1. If `!bIsAbsolute`, queries `GetCurrentDirectoryA(260, szPath)`; otherwise copies `pFolder->CStr()` into `szPath`.
 * 2. Ensures `szPath` ends with `'\\'`, then appends `pFolder->CStr()` when `!bIsAbsolute`.
 * 3. Probes directory existence via `CreateFileA(szPath, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, 0)`. If valid, closes the handle and returns `true`.
 * 4. Otherwise, if `bCreateIfMissing` is true and `CreateDirectoryA(szPath, 0)` succeeds, logs `"-- ALIAS: Created folder '%s'\n"` and returns `true`.
 * 5. On failure, formats `"The %s subfolder is missing, please reinstall the game to correct this."`, displays `"Jade Empire Error"` (`MB_ICONERROR`), calls `exit(0)` if `!bCreateIfMissing`, and returns `false`.
 */

#include "je_common.h"
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

extern "C" void __cdecl LogAliasDebug(const char* szFmt, ...);

class CAliasFolderName {
public:
    const char* CStr();
};

static __declspec(noinline) bool EnsureAliasFolder(bool bIsAbsolute, CAliasFolderName* pFolder, bool bCreateIfMissing) {
    char szPath[260];
    char szError[128];

    if (!bIsAbsolute) {
        GetCurrentDirectoryA(260, szPath);
    } else {
        strcpy(szPath, pFolder->CStr());
    }

    if (szPath[strlen(szPath) - 1] != '\\') {
        strcat(szPath, "\\");
    }

    if (!bIsAbsolute) {
        strcat(szPath, pFolder->CStr());
    }

    HANDLE hDir = CreateFileA(
        szPath,
        GENERIC_READ,
        FILE_SHARE_READ,
        0,
        OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS,
        0);
    if (hDir != INVALID_HANDLE_VALUE) {
        CloseHandle(hDir);
        return true;
    }

    if (bCreateIfMissing && CreateDirectoryA(szPath, 0)) {
        LogAliasDebug("-- ALIAS: Created folder '%s'\n", pFolder->CStr());
        return true;
    }

    sprintf(szError, "The %s subfolder is missing, please reinstall the game to correct this.", pFolder->CStr());
    MessageBoxA(0, szError, "Jade Empire Error", MB_ICONERROR);
    if (!bCreateIfMissing) {
        exit(0);
    }
    return false;
}

bool ValidateAliasDirectory(CAliasFolderName* pFolder, bool bIsAbsolute, bool bCreateIfMissing) {
    return EnsureAliasFolder(bIsAbsolute, pFolder, bCreateIfMissing);
}
