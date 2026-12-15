// Function: je_crt_00478450
// Address:  0x00478450 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:22:52.682Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478450
/*
 * Notes:
 * CResWOK::OnResourceServiced is the Aurora engine resource-servicing callback for binary walkmesh (.wok) resources. When the resource manager completes loading a WOK resource buffer, this method initializes the walkmesh header and data pointers and verifies the 8-byte "WOK V1.0" file magic.
 * 
 * Struct layout (CResWOK, derived from CRes, __thiscall):
 * - +0x10 (m_pResourceData): raw resource buffer populated by CResMan.
 * - +0x18 (m_nResourceSize): size in bytes of the loaded resource buffer.
 * - +0x28 (m_bLoaded): boolean flag indicating whether OnResourceServiced has already initialized the walkmesh.
 * - +0x2C (m_nWalkmeshSize): cached copy of m_nResourceSize.
 * - +0x30 (m_pWalkmeshData): cached pointer to raw walkmesh buffer.
 * - +0x34 (m_pWalkmeshHeader): pointer to the validated WOK header (cleared to nullptr if the magic signature does not match).
 * 
 * Algorithm & edge cases:
 * 1. Returns 0 immediately if m_pResourceData is null (resource not yet loaded).
 * 2. Returns 1 immediately if m_bLoaded is already non-zero (idempotent re-entry).
 * 3. Copies m_nResourceSize to m_nWalkmeshSize and m_pResourceData to both m_pWalkmeshData and m_pWalkmeshHeader.
 * 4. Calls strncmp(m_pResourceData, "WOK V1.0", 8) (0x006b2c80). If non-zero, clears m_pWalkmeshHeader to nullptr while still setting m_bLoaded = 1 and returning 1.
 * 
 * Compiler codegen: MSVC 7.1 (/O2 /Oy) preserves esi (this), interleaves the three field stores with the strncmp argument pushes before the call, and shares mov eax, 1 for both m_bLoaded and the return value.
 */

#include "je_common.h"
#include <string.h>

class CResWOK {
public:
    uint8_t m_pad00[0x10];
    void* m_pResourceData;
    uint8_t m_pad14[0x4];
    uint32_t m_nResourceSize;
    uint8_t m_pad1C[0xC];
    int m_bLoaded;
    uint32_t m_nWalkmeshSize;
    void* m_pWalkmeshData;
    void* m_pWalkmeshHeader;

    int OnResourceServiced();
};

int CResWOK::OnResourceServiced() {
    if (m_pResourceData == 0) {
        return 0;
    }
    if (m_bLoaded) {
        return 1;
    }
    m_nWalkmeshSize = m_nResourceSize;
    m_pWalkmeshData = m_pResourceData;
    m_pWalkmeshHeader = m_pResourceData;
    if (strncmp(static_cast<const char*>(m_pResourceData), "WOK V1.0", 8) != 0) {
        m_pWalkmeshHeader = 0;
    }
    m_bLoaded = 1;
    return 1;
}
