// Function: je_res_00651720
// Address:  0x00651720 (323 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:06:58.591Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651720
/*
 * Notes:
 * CResGFF::AddField (0x00651720, 323 bytes) appends a new typed field entry to a struct inside an in-memory BioWare Aurora GFF (Generic File Format) resource.
 * 
 * Parameters:
 * - this (CResGFF*, ecx): GFF resource writer/editor holding m_nFieldGrowStep (+0x2C), m_pHeader (+0x40), m_pStructs (+0x44), m_pFields (+0x4C), m_nFieldAlloc (+0x50), and m_pFieldIndicesBase (+0x64).
 * - pStruct (CResStruct*): Handle containing m_nId (+0x00), validated against m_pHeader->m_nStructCount (+0x0C) to resolve the 12-byte CGFFStruct entry in m_pStructs.
 * - szLabel (const char*): Non-null field label string registered via AddLabel (0x00650a20).
 * - nType (uint32_t): GFF field type enum stored in CGFFField::m_nType (+0x00).
 * 
 * Algorithm & Side Effects:
 * 1. Returns NULL immediately if szLabel is NULL or GetStruct(pStruct) fails (null pStruct/header/structs or out-of-range struct index).
 * 2. Reads nFieldIdx = m_pHeader->m_nFieldCount (+0x14). If nFieldIdx >= m_nFieldAlloc, grows the CGFFField array by m_nFieldGrowStep (doubling m_nFieldGrowStep each reallocation), copies existing 12-byte entries via memcpy, frees the old array, and updates m_pFields.
 * 3. Increments m_pHeader->m_nFieldCount. Updates the parent CGFFStruct's field linkage: when m_nFieldCount == 0, stores nFieldIdx directly in m_nDataOrIndex; when == 1, allocates an 8-byte field-index array via AllocFieldIndices (0x00650c50) with old offset -1 and migrates the existing single index to slot 0; when > 1, resizes the existing byte-offset array from nCount*4 to nCount*4+4 bytes. Writes nFieldIdx at pIndices[nCount] and stores the byte offset relative to m_pFieldIndicesBase back into m_nDataOrIndex.
 * 4. Increments pRawStruct->m_nFieldCount, populates m_pFields[nFieldIdx] with AddLabel(szLabel), nType, and sentinel m_nDataOrOffset = 0xFFFFFFFF, and returns a pointer to the new CGFFField.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 inlines GetStruct and fuses the shared pIndices[nCount] and relative-offset store after the nCount == 1 vs > 1 branch. Exponential growth (m_nFieldGrowStep *= 2) emits lea edx, [eax+eax], and sizeof(CGFFField) == 12 uses lea reg, [reg + reg*2] followed by shl 2.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

void* __cdecl operator new(uint32_t nSize);
void __cdecl operator delete(void* pMem);
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, uint32_t nSize);

struct CResStruct {
    uint32_t m_nId;
};

struct CGFFHeader {
    uint8_t m_pad00[0x0C];
    uint32_t m_nStructCount;
    uint8_t m_pad10[0x04];
    uint32_t m_nFieldCount;
};

struct CGFFStruct {
    uint32_t m_nType;
    uint32_t m_nDataOrIndex;
    uint32_t m_nFieldCount;
};

struct CGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrOffset;
};

class CResGFF {
public:
    uint8_t m_pad00[0x2C];
    uint32_t m_nFieldGrowStep;
    uint8_t m_pad30[0x10];
    CGFFHeader* m_pHeader;
    CGFFStruct* m_pStructs;
    uint8_t m_pad48[0x04];
    CGFFField* m_pFields;
    uint32_t m_nFieldAlloc;
    uint8_t m_pad54[0x10];
    uint8_t* m_pFieldIndicesBase;

    uint32_t AddLabel(const char* szLabel);
    uint32_t* AllocFieldIndices(uint32_t nOldOffset, uint32_t nOldSize, uint32_t nNewSize);

    CGFFStruct* GetStruct(CResStruct* pStruct) {
        if (!pStruct || !m_pHeader || !m_pStructs || pStruct->m_nId >= m_pHeader->m_nStructCount) {
            return 0;
        }
        return &m_pStructs[pStruct->m_nId];
    }

    CGFFField* AddField(CResStruct* pStruct, const char* szLabel, uint32_t nType);
};

CGFFField* CResGFF::AddField(CResStruct* pStruct, const char* szLabel, uint32_t nType) {
    if (!szLabel) {
        return 0;
    }

    CGFFStruct* pRawStruct = GetStruct(pStruct);
    if (!pRawStruct) {
        return 0;
    }

    uint32_t nFieldIdx = m_pHeader->m_nFieldCount;
    if (nFieldIdx >= m_nFieldAlloc) {
        m_nFieldAlloc = nFieldIdx + m_nFieldGrowStep;
        m_nFieldGrowStep *= 2;

        CGFFField* pNewFields = new CGFFField[m_nFieldAlloc];
        memcpy(pNewFields, m_pFields, nFieldIdx * sizeof(CGFFField));
        delete[] m_pFields;
        m_pFields = pNewFields;
    }

    m_pHeader->m_nFieldCount = nFieldIdx + 1;

    uint32_t nCount = pRawStruct->m_nFieldCount;
    if (nCount == 0) {
        pRawStruct->m_nDataOrIndex = nFieldIdx;
    } else {
        uint32_t* pIndices;
        if (nCount == 1) {
            pIndices = AllocFieldIndices(0xFFFFFFFFu, 0, 8);
            if (!pIndices) {
                return 0;
            }
            pIndices[0] = pRawStruct->m_nDataOrIndex;
        } else {
            pIndices = AllocFieldIndices(pRawStruct->m_nDataOrIndex, nCount * 4, nCount * 4 + 4);
            if (!pIndices) {
                return 0;
            }
        }
        pIndices[nCount] = nFieldIdx;
        pRawStruct->m_nDataOrIndex = (uint32_t)((uint8_t*)pIndices - m_pFieldIndicesBase);
    }

    pRawStruct->m_nFieldCount = nCount + 1;
    m_pFields[nFieldIdx].m_nLabelIndex = AddLabel(szLabel);
    m_pFields[nFieldIdx].m_nType = nType;
    m_pFields[nFieldIdx].m_nDataOrOffset = 0xFFFFFFFFu;
    return &m_pFields[nFieldIdx];
}
