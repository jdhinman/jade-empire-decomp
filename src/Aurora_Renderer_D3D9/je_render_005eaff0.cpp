// Function: je_render_005eaff0
// Address:  0x005eaff0 (271 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:24:07.495Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eaff0
/*
 * Notes:
 * CAuroraArea::SaveVisFile (Aurora_Renderer_D3D9.cpp, VA 0x005eaff0, 271 bytes, __thiscall, ret 0x8) exports an area's room-to-room visibility graph to an Aurora Engine ASCII .VIS file.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> ebx): CAuroraArea*, holding the room pointer array CAuroraRoom** m_ppRooms at +0x48c and int m_nNumRooms at +0x490.
 * - CAuroraRoom layout: CAuroraRoom** m_ppVisibleRooms at +0x64, int m_nNumVisibleRooms at +0x68, and inline null-terminated room name buffer char m_szName[] at +0xb0.
 * - szDir (arg0): Output directory path; if null or empty string, defaults to ".".
 * - szName (arg1): Base area filename (without extension).
 * - Return value: 1 on success, 0 if fopen fails.
 * 
 * Algorithm & Side Effects:
 * 1. Formats "%s/%s.VIS" into a 256-byte stack buffer (protected by a /GS stack security cookie at [esp+0x100]) using sprintf (0x006b2f2b), defaulting szDir to "." when null or empty.
 * 2. Opens the target file in text write mode ("w") via fopen (0x006b2b00). If fopen returns null, validates the security cookie and returns 0 immediately.
 * 3. Iterates i from 0 to m_nNumRooms - 1, writing each room header line "%s %d\n" (room name at +0xb0 and visible room count at +0x68) via fprintf (0x006b2aa4).
 * 4. For each room, iterates j from 0 to m_ppRooms[i]->m_nNumVisibleRooms - 1, writing each visible neighbor room as "  %s\n" via fprintf.
 * 5. Closes the file handle via fclose (0x006b2a4e), checks the security cookie, and returns 1.
 * 
 * Compiler Codegen Notes:
 * Indexing m_ppRooms[i] directly across the fprintf calls reproduces MSVC 7.1's conservative reload of m_ppRooms[i] after each C-library call, matching all 82 instructions and /GS cookie placement exactly.
 */

#include <stdio.h>

struct CAuroraRoom {
    unsigned char m_pad00[0x64];
    CAuroraRoom** m_ppVisibleRooms;
    int m_nNumVisibleRooms;
    unsigned char m_pad6c[0x44];
    char m_szName[64];
};

struct CAuroraArea {
    unsigned char m_pad00[0x48c];
    CAuroraRoom** m_ppRooms;
    int m_nNumRooms;

    int SaveVisFile(const char* szDir, const char* szName);
};

int CAuroraArea::SaveVisFile(const char* szDir, const char* szName) {
    char szFilename[256];

    if (szDir == 0 || szDir[0] == '\0') {
        szDir = ".";
    }

    sprintf(szFilename, "%s/%s.VIS", szDir, szName);
    FILE* pFile = fopen(szFilename, "w");
    if (pFile == 0) {
        return 0;
    }

    for (int i = 0; i < m_nNumRooms; i++) {
        fprintf(pFile, "%s %d\n", m_ppRooms[i]->m_szName, m_ppRooms[i]->m_nNumVisibleRooms);
        for (int j = 0; j < m_ppRooms[i]->m_nNumVisibleRooms; j++) {
            fprintf(pFile, "  %s\n", m_ppRooms[i]->m_ppVisibleRooms[j]->m_szName);
        }
    }

    fclose(pFile);
    return 1;
}
