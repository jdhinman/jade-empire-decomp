// Function: je_game_00461040
// Address:  0x00461040 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:09:20.404Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00461040
/*
 * Notes:
 * CGameObjectArray::DeleteObject(uint32_t* pObjectId) removes a game object entry from the Aurora Engine game object array by object ID and, on successful removal, clears the object's array registration and tags its object ID with the deleted-object bit flag.
 * 
 * Parameters and object layout (this in ECX, __thiscall, 1 stack argument, ret 0x4):
 * - pObjectId (uint32_t*, [esp + 0x4]): pointer/reference to the 32-bit OBJECT_ID to remove from the object array.
 * - Local pObject (CGameObject*, [esp]): initialized to NULL and populated by the same-TU helper RemoveById(pObjectId, &pObject).
 * - CGameObject: polymorphic base object whose virtual slot +0xb0 (vtable index 44) is SetObjectArrayId(uint32_t) and whose offset +0x08 holds m_nObjectId (uint32_t).
 * - Globals g_nInvalidObjectId (0xffffffff) and g_nDeletedObjectFlag (0x00040000): Aurora OBJECT_ID sentinel and deleted-state flag constants.
 * 
 * Algorithm and side effects:
 * 1. Initializes local CGameObject* pObject = NULL and calls RemoveById(pObjectId, &pObject) on this.
 * 2. If RemoveById returns non-zero (failure/error status), returns that non-zero bool directly without modifying any object.
 * 3. On removal success (return value 0/false), calls pObject->SetObjectArrayId(0) through virtual slot +0xb0.
 * 4. Checks whether pObject->m_nObjectId equals g_nInvalidObjectId (0xffffffff); if so, resets m_nObjectId to 0.
 * 5. Sets the g_nDeletedObjectFlag (0x40000) bit in pObject->m_nObjectId and returns false (0, success).
 * 
 * Edge cases and codegen notes:
 * - pObject is guaranteed non-null whenever RemoveById returns 0.
 * - Under MSVC 7.1 (/O2 /Oy), because RemoveById is defined in the same translation unit as DeleteObject, intra-TU analysis preserves exact register coloring and schedules push esi followed immediately by mov esi, DWORD PTR [esp + 0x4] before the virtual dispatch.
 */

#include "je_common.h"

extern uint32_t g_nInvalidObjectId;
extern uint32_t g_nDeletedObjectFlag;

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void SetObjectArrayId(uint32_t nObjectId);

    uint32_t m_nObjectType;
    uint32_t m_nObjectId;

    void MarkDeleted() {
        SetObjectArrayId(0);
        if (m_nObjectId == g_nInvalidObjectId) {
            m_nObjectId = 0;
        }
        m_nObjectId |= g_nDeletedObjectFlag;
    }
};

class CGameObjectArray {
public:
    __declspec(noinline) bool RemoveById(uint32_t* pObjectId, CGameObject** ppOutObject) {
        *ppOutObject = (CGameObject*)pObjectId;
        return pObjectId != 0;
    }
    bool DeleteObject(uint32_t* pObjectId);
};

bool CGameObjectArray::DeleteObject(uint32_t* pObjectId) {
    CGameObject* pObject = 0;
    bool bFailed = RemoveById(pObjectId, &pObject);
    if (!bFailed) {
        pObject->MarkDeleted();
        return false;
    }
    return bFailed;
}
