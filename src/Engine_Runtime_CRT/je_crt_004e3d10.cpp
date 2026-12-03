// Function: je_crt_004e3d10
// Address:  0x004e3d10 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:36:35.210Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e3d10
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall lookup method (VA 0x004E3D10, 78 bytes, ret 0x4, called by je_game_004b6a00). Searches an embedded linked list at Container+0x04 (passed as this in ECX via lea esi, [ecx+0x4] to LinkedList::GetNext at je_game_00654c00) for any element whose 16-bit key/type field at ListItem+0x70 equals the 32-bit parameter nKey, returning 1 if found or 0 otherwise. Struct layout: Container+0x04 holds LinkedList (head pointer m_pHead at LinkedList+0x04 / Container+0x08); each ListNode holds its payload pointer m_pData at +0x08; each ListItem holds uint16_t m_wKey at +0x70. Codegen rationale: calling GetHeadPos() before GetHead() where GetHead() uses (m_pHead == 0) ? 0 : m_pHead->m_pData makes MSVC .NET 2003 /O2 emit a single forward je over mov eax, [eax+0x8] without an extra jmp/xor eax, eax, schedules GetHeadPos() into edx/[esp+0x8], hoists [esp+0x10] into edi before the inverted loop, and compares movzx WORD PTR [eax+0x70] against edi. Edge cases: empty list (m_pHead == 0) skips the [eax+0x8] dereference and exits immediately returning 0; keys above 0xFFFF never match due to zero-extension.
 */

#include "je_common.h"

struct ListItem {
    uint8_t pad00[0x70];
    uint16_t m_wKey;
};

struct ListNode {
    ListNode* m_pPrev;
    ListNode* m_pNext;
    ListItem* m_pData;
};

struct LinkedList {
    uint32_t m_nField00;
    ListNode* m_pHead;

    ListItem* GetNext(ListNode** ppNode);
    ListItem* GetHead() { return (m_pHead == 0) ? 0 : m_pHead->m_pData; }
    ListNode* GetHeadPos() { return m_pHead; }
};

struct Container {
    uint32_t m_nField00;
    LinkedList m_list;

    int32_t sub_004e3d10(uint32_t nKey);
};

int32_t Container::sub_004e3d10(uint32_t nKey) {
    ListNode* pPos = m_list.GetHeadPos();
    ListItem* pItem = m_list.GetHead();
    while (pPos != 0) {
        if (pItem->m_wKey == nKey) {
            return 1;
        }
        pItem = m_list.GetNext(&pPos);
    }
    return 0;
}
