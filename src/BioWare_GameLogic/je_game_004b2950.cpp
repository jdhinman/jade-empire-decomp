// Function: je_game_004b2950
// Address:  0x004b2950 (367 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:27:16.951Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b2950
/*
 * Notes:
 * Subsystem & Purpose: CArea::LoadFogOfWar(CResStruct* pStruct, CResGFF* pGff) (VA 0x004b2950, 367 bytes, BioWare_GameLogic.cpp) deserializes an area's fog-of-war exploration bitmask from a savegame GFF struct into the area's 2D row-major uint32_t bitgrid and marks the entire fog-of-war grid dirty for minimap texture regeneration.
 * 
 * Calling Convention & Registers: MSVC __thiscall (this in ECX, preserved in ESI; stack args pStruct at [esp+4] -> EBX, pGff at [esp+8] -> EBP; callee cleans 8 bytes via ret 0x8; local frame 0x8 bytes for bSuccess and row-pointer scratch; returns void).
 * 
 * Struct Layout & Callees:
 * - CArea fields: +0x190 unsigned int** m_ppFogRows (row pointer array, cleared to NULL before load); +0x194 int m_nFogWidth (cells/bits per row); +0x198 int m_nFogHeight (row count); +0x19C..+0x1A8 int m_nDirtyMinX/MinY/MaxX/MaxY (dirty bounding rect reset to (0, 0, m_nFogWidth, m_nFogHeight)).
 * - Callees: CResGFF::ReadFieldINT (je_res_00651bf0) for 'FogOfWarW' and 'FogOfWarH'; CArea::AllocFogOfWar (je_game_004ae390); CRT ceil (je_crt_006b43f0); operator new (je_crt_006b27aa); CResGFF::ReadFieldVOID (je_res_00652300) for 'FogOfWar'; operator delete (je_crt_006b2306).
 * 
 * Edge Cases & Invariants: If either FogOfWarW or FogOfWarH is 0 (or missing, defaulting to 0), allocation and GFF blob read are skipped and the dirty rect is still updated to (0, 0, m_nFogWidth, m_nFogHeight). Each row packs 32 explored-cell bits per uint32_t word (ceil(width / 32.0f) words per row).
 * 
 * MSVC .NET 2003 Codegen Notes: Including <math.h> (rather than a bare extern "C" ceil declaration) and calling ceil((double)((float)m_nFogWidth / 32.0f)) disambiguates the C++ <math.h> float/double overloads while carrying MSVC CRT math attributes (matching sibling CArea::UpdateFogOfWar at 0x004b2730). Under /O2 /G7, dividing by 32.0f strength-reduces to fmul 0.03125f, *4 lowers to two add edx,edx instructions, and MSVC schedules mov edx,[esi+0x198] between movzx eax,[esp+0x20] and or ah,0xc inside the inline x87 truncation sequence for an exact 110/110 (100%) full-TU match.
 */

#include <math.h>

struct CResStruct;

struct CResGFF {
    int ReadFieldINT(CResStruct* pStruct, const char* pFieldName, int* pSuccess, int nDefault);
    void ReadFieldVOID(CResStruct* pStruct, void* pData, int nSize, const char* pFieldName, int* pSuccess, int nDefault);
};

struct CArea {
    unsigned int m_pad00[100];
    unsigned int** m_ppFogRows;
    int m_nFogWidth;
    int m_nFogHeight;
    int m_nDirtyMinX;
    int m_nDirtyMinY;
    int m_nDirtyMaxX;
    int m_nDirtyMaxY;

    void AllocFogOfWar();
    void LoadFogOfWar(CResStruct* pStruct, CResGFF* pGff);
};

void CArea::LoadFogOfWar(CResStruct* pStruct, CResGFF* pGff) {
    int bSuccess = 0;
    m_ppFogRows = 0;
    m_nFogWidth = pGff->ReadFieldINT(pStruct, "FogOfWarW", &bSuccess, 0);
    m_nFogHeight = pGff->ReadFieldINT(pStruct, "FogOfWarH", &bSuccess, 0);
    if (m_nFogWidth != 0 && m_nFogHeight != 0) {
        AllocFogOfWar();
        int nWordsPerRow = (int)ceil((double)((float)m_nFogWidth / 32.0f));
        unsigned int* pBuffer = new unsigned int[m_nFogHeight * nWordsPerRow];
        pGff->ReadFieldVOID(pStruct, pBuffer, m_nFogHeight * nWordsPerRow * 4, "FogOfWar", &bSuccess, 0);
        for (int y = 0; y < m_nFogHeight; ++y) {
            for (int x = 0; x < nWordsPerRow; ++x) {
                m_ppFogRows[y][x] = pBuffer[y * nWordsPerRow + x];
            }
        }
        delete[] pBuffer;
    }
    m_nDirtyMinX = 0;
    m_nDirtyMinY = 0;
    m_nDirtyMaxX = m_nFogWidth;
    m_nDirtyMaxY = m_nFogHeight;
}
