// Function: je_res_00652820
// Address:  0x00652820 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:37:29.946Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652820
/*
 * Notes:
 * CResGFF::WriteFieldCExoString writes a BioWare GFF type-10 (CExoString) field into a target GFF structure. Using the __thiscall convention with three stack parameters—pStruct (CResStruct*), pValue (CExoString*), and szFieldName (const char*, cleaned via ret 0xC)—it first validates that both pStruct and szFieldName are non-null, returning 0 on failure.
 * 
 * If m_bNeedsPrepare (offset +0x98) is non-zero, it calls PrepareForWrite() to transition the GFF buffer into mutable write mode. It then creates or locates the field entry via AddField(pStruct, szFieldName, 0xA). If AddField succeeds, it queries the string length nLen via pValue->GetLength(), allocates nLen + 4 bytes from the GFF field-data block via AllocateFieldData(-1, 0, nLen + 4), and returns 0 if allocation fails. Otherwise, it stores the relative byte offset (pBuf - m_pFieldDataBlock, with m_pFieldDataBlock at +0x5C) into pField->m_nDataOrOffset (+0x08), writes the 32-bit length prefix *(int*)pBuf = nLen, copies nLen characters from pValue->CStr() into pBuf + 4 via memcpy, and returns 1.
 * 
 * Under MSVC 7.1 /O2 /Oi, memcpy inlines as rep movsd followed by rep movsb, and the late push ebp preserves exact register allocation (ebx/esi/edi/ebp) across all 66 instructions.
 */

#include <string.h>

class CExoString {
public:
    int GetLength();
    const char* CStr();
};

struct CResGFFField {
    unsigned int m_nType;
    unsigned int m_nLabelIndex;
    unsigned int m_nDataOrOffset;
};

struct CResStruct {
    unsigned int m_nIndex;
};

class CResGFF {
public:
    unsigned char m_pad00[0x5c];
    unsigned char* m_pFieldDataBlock;
    unsigned char m_pad60[0x38];
    int m_bNeedsPrepare;

    void PrepareForWrite();
    CResGFFField* AddField(CResStruct* pStruct, const char* szFieldName, unsigned int nType);
    unsigned char* AllocateFieldData(int nIndex, int nFlags, int nSize);

    int WriteFieldCExoString(CResStruct* pStruct, CExoString* pValue, const char* szFieldName);
};

int CResGFF::WriteFieldCExoString(CResStruct* pStruct, CExoString* pValue, const char* szFieldName) {
    if (!pStruct || !szFieldName) {
        return 0;
    }

    if (m_bNeedsPrepare) {
        PrepareForWrite();
    }

    CResGFFField* pField = AddField(pStruct, szFieldName, 0xa);
    if (!pField) {
        return 0;
    }

    int nLen = pValue->GetLength();
    unsigned char* pBuf = AllocateFieldData(-1, 0, nLen + 4);
    if (!pBuf) {
        return 0;
    }

    pField->m_nDataOrOffset = (unsigned int)(pBuf - m_pFieldDataBlock);
    *(int*)pBuf = nLen;
    memcpy(pBuf + 4, pValue->CStr(), nLen);
    return 1;
}
