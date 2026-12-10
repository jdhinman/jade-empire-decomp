// Function: je_render_0064abc0
// Address:  0x0064abc0 (253 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:40:21.690Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064abc0
/*
 * Notes:
 * CAurTextureDialog::AddNamedEntry (0x0064ABC0) creates a new texture entry object, appends it to the dialog's dynamic entry array, copies its name string, optionally registers it in the resource table, and refreshes the owning UI dialog view.
 * 
 * Parameters (thiscall):
 * - this (ECX): CAurTextureDialog* subobject pointer (embedded at offset +0x29C inside CAurTextureDialogOwner).
 * - szName ([esp+4]): const char* null-terminated entry name to assign to the newly created CTextureEntry.
 * 
 * Key Structure Offsets:
 * - CTextureEntry (0x24 bytes): vptr (+0x00), char* m_szName (+0x04), m_nField08/0C (+0x08/+0x0C), uint16_t m_nField10/12 (+0x10/+0x12), m_nField14 (+0x14), m_nField18/1C (+0x18/+0x1C), m_nField20 (+0x20).
 * - CAurTextureDialog + 0x08: CResourceTable* m_pResourceTable (optional registration table).
 * - CAurTextureDialog + 0x24: CTextureEntryList m_aEntries (`m_pElements`, `m_nNumElements`, `m_nArraySize` at +0x24, +0x28, +0x2C).
 * - CAurTextureDialog + 0x50: uint32_t m_nResourceTag passed to CResourceTable::RegisterEntry.
 * - Enclosing CAurTextureDialogOwner located at `(uint8_t*)this - 0x29C`.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates and zero-initializes a 0x24-byte CTextureEntry via `new CTextureEntry()`.
 * 2. Appends the entry to `m_aEntries`, growing capacity via `Allocate(m_nArraySize ? m_nArraySize * 2 : 8)` if full, and records `nIndex = m_aEntries.m_nNumElements - 1`.
 * 3. Assigns `szName` via `SetName(szName)`: computes length with `strlen`, allocates `new char[nLen + 1]`, null-terminates `m_szName[nLen] = '\0'`, copies bytes via `strncpy`, and frees any prior buffer via `delete[]`.
 * 4. If `m_pResourceTable` is non-null, clears `pEntry->m_nField18` and `m_nField1C`, registers the entry via `m_pResourceTable->RegisterEntry(pEntry, m_nResourceTag, 0)`, and notifies the enclosing owner via `NotifyItemAdded(nIndex)`.
 * 5. Calls `RefreshView()` on the enclosing owner (`this - 0x29C`).
 * 
 * Compiler Codegen Notes:
 * Marking `CTextureEntry::SetName` `__forceinline` matches the original binary's inlined string copy (which emits the `/Oi` inline `strlen` loop, `operator new[]`, `strncpy`, and conditional `operator delete[]`), causing MSVC 7.1 to spill `this` to `[esp+0x14]` (`ebx`), hold `pEntry` in `edi`, and hold `nIndex` in `ebp` across the registration call.
 */

#include "je_common.h"
#include <string.h>
#include <stdlib.h>

class CTextureEntry {
public:
    virtual ~CTextureEntry();

    char* m_szName;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint16_t m_nField10;
    uint16_t m_nField12;
    uint32_t m_nField14;
    uint32_t m_nField18;
    uint32_t m_nField1C;
    uint32_t m_nField20;

    CTextureEntry() {
        m_szName = 0;
        m_nField20 = 0;
        m_nField08 = 0;
        m_nField0C = 0;
        m_nField10 = 0;
        m_nField12 = 0;
        m_nField14 = 0;
        m_nField18 = 0;
        m_nField1C = 0;
    }

    __forceinline void SetName(const char* szName) {
        size_t nLen = strlen(szName);
        char* pOld = m_szName;
        m_szName = new char[nLen + 1];
        m_szName[nLen] = '\0';
        strncpy(m_szName, szName, nLen);
        if (pOld) {
            delete[] pOld;
        }
    }
};

class CTextureEntryList {
public:
    CTextureEntry** m_pElements;
    int32_t m_nNumElements;
    int32_t m_nArraySize;

    void Allocate(int32_t nNewSize);

    void Add(CTextureEntry* pEntry) {
        if (m_nNumElements == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElements[m_nNumElements] = pEntry;
        ++m_nNumElements;
    }
};

class CResourceTable {
public:
    void RegisterEntry(CTextureEntry* pEntry, uint32_t nTag, uint32_t nFlags);
};

class CAurTextureDialog;

class CAurTextureDialogOwner {
public:
    void NotifyItemAdded(int32_t nIndex);
    void RefreshView();
};

class CAurTextureDialog {
public:
    uint8_t m_pad00[0x08];
    CResourceTable* m_pResourceTable;
    uint8_t m_pad0C[0x18];
    CTextureEntryList m_aEntries;
    uint8_t m_pad30[0x20];
    uint32_t m_nResourceTag;

    void AddNamedEntry(const char* szName);
};

void CAurTextureDialog::AddNamedEntry(const char* szName) {
    CTextureEntry* pEntry = new CTextureEntry();
    m_aEntries.Add(pEntry);
    int32_t nIndex = m_aEntries.m_nNumElements - 1;
    pEntry->SetName(szName);

    if (m_pResourceTable) {
        pEntry->m_nField18 = 0;
        pEntry->m_nField1C = 0;
        m_pResourceTable->RegisterEntry(pEntry, m_nResourceTag, 0);
        ((CAurTextureDialogOwner*)((uint8_t*)this - 0x29C))->NotifyItemAdded(nIndex);
    }
    ((CAurTextureDialogOwner*)((uint8_t*)this - 0x29C))->RefreshView();
}
