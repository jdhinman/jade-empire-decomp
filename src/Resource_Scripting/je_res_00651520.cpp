// Function: je_res_00651520
// Address:  0x00651520 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:22:58.924Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651520
/*
 * Notes:
 * CResGFF::GetTotalSize computes the total serialized byte size of an in-memory BioWare GFF V3.2 resource from its file header.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): `CResGFF*` instance. Offset `0x40` holds `CResGFFFileHeader* m_pFileHeader`.
 * - `CResGFFFileHeader` (56 / `0x38` bytes): standard Aurora/Odyssey GFF header storing section offsets and counts (`m_nStructCount` at `0x0C`, `m_nFieldCount` at `0x14`, `m_nLabelCount` at `0x1C`, `m_nFieldDataCount` at `0x24`, `m_nFieldIndicesCount` at `0x2C`, `m_nListIndicesCount` at `0x34`).
 * 
 * Algorithm & Return Value:
 * - If `m_pFileHeader` is null, returns `0` immediately without dereferencing the header.
 * - Otherwise sums the fixed 56-byte header (`sizeof(CResGFFFileHeader)`), 12 bytes per struct entry (`sizeof(CResStructInternal)`), 12 bytes per field entry (`sizeof(CResFieldInternal)`), 16 bytes per label entry (`sizeof(CResLabel)`), and the raw byte counts of the field data, field indices, and list indices sections.
 * - No state is mutated; callers such as GFF buffer packing/serialization use the returned byte count to size output buffers or validate total resource length.
 * 
 * Codegen Details:
 * - MSVC 7.1 `/O2` factors the two 12-byte entry counts into `(m_nFieldCount + m_nStructCount) * 12` using `lea ecx, [ecx+ecx*2]` followed by `lea ecx, [edx+ecx*4]`, computes `m_nLabelCount * 16` via `shl edx, 4`, and folds `m_nFieldDataCount` plus the `0x38` header constant into a final `lea eax, [ecx+edx*1+0x38]`.
 */

#include "je_common.h"

struct CResGFFFileHeader {
    uint32_t m_nFileType;
    uint32_t m_nFileVersion;
    uint32_t m_nStructOffset;
    uint32_t m_nStructCount;
    uint32_t m_nFieldOffset;
    uint32_t m_nFieldCount;
    uint32_t m_nLabelOffset;
    uint32_t m_nLabelCount;
    uint32_t m_nFieldDataOffset;
    uint32_t m_nFieldDataCount;
    uint32_t m_nFieldIndicesOffset;
    uint32_t m_nFieldIndicesCount;
    uint32_t m_nListIndicesOffset;
    uint32_t m_nListIndicesCount;
};

struct CResStructInternal {
    uint32_t m_nType;
    uint32_t m_nDataOrDataOffset;
    uint32_t m_nFieldCount;
};

struct CResFieldInternal {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

struct CResLabel {
    char m_szLabel[16];
};

class CResGFF {
public:
    uint8_t m_pad00[0x40];
    CResGFFFileHeader* m_pFileHeader;

    uint32_t GetTotalSize();
};

uint32_t CResGFF::GetTotalSize() {
    if (!m_pFileHeader) {
        return 0;
    }

    return sizeof(CResGFFFileHeader)
        + m_pFileHeader->m_nStructCount * sizeof(CResStructInternal)
        + m_pFileHeader->m_nFieldCount * sizeof(CResFieldInternal)
        + m_pFileHeader->m_nLabelCount * sizeof(CResLabel)
        + m_pFileHeader->m_nFieldDataCount
        + m_pFileHeader->m_nFieldIndicesCount
        + m_pFileHeader->m_nListIndicesCount;
}
