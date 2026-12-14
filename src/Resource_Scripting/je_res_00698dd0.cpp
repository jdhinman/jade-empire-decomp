// Function: je_res_00698dd0
// Address:  0x00698dd0 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:54:07.922Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00698dd0
/*
 * Notes:
 * CScriptCompiler::GetTypeSize computes the stack size in bytes for an Aurora NWScript type descriptor string, recursively summing field sizes for user-defined struct types.
 * 
 * Subsystem & Parameters:
 * - Part of the NWScript compiler / resource subsystem (CScriptCompiler, __thiscall).
 * - Takes CExoString* pTypeString encoding a single-letter type prefix ('i' int, 'f' float, 'o' object, 's' string, 'e' engine/effect, 't' struct followed by decimal struct index, 'v' void).
 * - Returns the byte size on the NWScript VM stack (4 bytes for scalar/reference/default types, 0 bytes for void, or the recursive sum of field sizes for structs).
 * 
 * Key Struct Layout & Offsets:
 * - CScriptCompiler::m_pStructFieldCount at +0x28 points to an array of per-struct field counts (int[]).
 * - CScriptCompiler::m_ppStructFields at +0x30 points to an array of SScriptStructField* arrays, where each SScriptStructField is 0x0C bytes with its CExoString type descriptor at offset +0x00.
 * 
 * Algorithm & Edge Cases:
 * - Empty type strings (GetLength() == 0) fall back to 4 bytes.
 * - Scalar and engine types ('i', 'f', 'o', 's', 'e') immediately return 4.
 * - Struct types ('t') parse the numeric struct index via atoi(pTypeString->CStr() + 1) and recursively call GetTypeSize on each field's m_sType, accumulating the total byte size in ebp (returning 0 if field count <= 0).
 * - Void ('v') returns 0; any other unrecognized prefix defaults to 4.
 * 
 * Compiler Codegen Notes:
 * - MSVC 7.1 (/O2) folds the final (cType == 'v' ? 0 : 4) check into a branchless sete cl / dec ecx / and ecx, 4 sequence, and reuses the stack argument slot [esp+0x14] as the struct field countdown counter.
 */

#include <stdlib.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    int GetLength();
    char* CStr();
};

struct SScriptStructField {
    CExoString m_sType;
    int m_nReserved;
};

class CScriptCompiler {
public:
    unsigned char m_pad00[0x28];
    int* m_pStructFieldCount;
    unsigned char m_pad2C[0x4];
    SScriptStructField** m_ppStructFields;

    int GetTypeSize(CExoString* pTypeString);
};

int CScriptCompiler::GetTypeSize(CExoString* pTypeString)
{
    if (pTypeString->GetLength() == 0)
    {
        return 4;
    }

    char cType = pTypeString->CStr()[0];
    if (cType == 'i' || cType == 'f' || cType == 'o' || cType == 's' || cType == 'e')
    {
        return 4;
    }

    if (cType == 't')
    {
        int nStructIndex = atoi(pTypeString->CStr() + 1);
        int nCount = m_pStructFieldCount[nStructIndex];
        int nTotalSize = 0;
        for (int i = 0; i < nCount; ++i)
        {
            nTotalSize += GetTypeSize(&m_ppStructFields[nStructIndex][i].m_sType);
        }
        return nTotalSize;
    }

    if (cType == 'v')
    {
        return 0;
    }

    return 4;
}
