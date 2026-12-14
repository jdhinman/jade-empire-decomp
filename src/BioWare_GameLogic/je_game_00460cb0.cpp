// Function: je_game_00460cb0
// Address:  0x00460cb0 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:49:36.896Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00460cb0
/*
 * Notes:
 * BioWare Aurora Engine object handle resolver `CGameObjectArray::GetGameObject(unsigned int* pObjectId, CGameObject** ppOutObject)` (165 bytes, `__thiscall`, `ret 0x8`).
 * 
 * Role & Subsystem:
 * Decodes a packed 32-bit Aurora game object ID into an index within the global server/client `CGameObjectArray` table, validates bounds and deletion flags, and writes the resolved `CGameObject*` to `*ppOutObject`.
 * 
 * Parameters & Key Globals / Struct Offsets:
 * - `this` (`ecx`): `CGameObjectArray*` instance.
 *   - `+0x00`: `CGameObject** m_ppArray` — flat pointer table storing character objects followed by non-character objects.
 *   - `+0x04`: `unsigned int m_nCharArraySize` — number of character slots at the front of `m_ppArray`.
 *   - `+0x08`: `unsigned int m_nNonCharArraySize` — number of non-character slots immediately following character slots.
 * - `pObjectId` (`[esp+0x10]`): Pointer to the packed 32-bit object ID.
 * - `ppOutObject` (`[esp+0x14]`): Output pointer receiving the resolved `CGameObject*` (zeroed on failure).
 * - Global bitfield descriptors (`0x006E8338`..`0x006E836C`): `g_nObjTypeMask` (`0xF8000000`), `g_nObjTypeShift` (`27`), `g_nObjDeletedMask` (`0x40000`), `g_nObjCharFlagMask` (`0x20000`), `g_nObjNonCharIndexMask` (`0x3FFF`), `g_nObjCharIndexMask` (`0x1FFFF`), and their shift counts (`0`).
 * 
 * Algorithm & Side Effects:
 * 1. Extracts the slot index using either the character mask/shift (if bit `0x20000` is set) or the non-character mask/shift.
 * 2. If the 5-bit type field (`bits 27..31`) equals `7`, clamps `nIndex = 0`.
 * 3. Initializes `*ppOutObject = 0`.
 * 4. For non-character IDs, offsets `nIndex += m_nCharArraySize`.
 * 5. Returns status `1` if a character index is `>= m_nCharArraySize`, `2` if a non-character index is `>= m_nCharArraySize + m_nNonCharArraySize`, or `3` if the deleted/invalid bit (`0x40000`) is set.
 * 6. Otherwise stores `m_ppArray[nIndex]` into `*ppOutObject` and returns `0` (success).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` reloads `*pObjectId` after `*ppOutObject = 0` due to potential pointer aliasing, keeping `m_ppArray` lookup and all four status-code epilogues (`al = 1, 2, 3, 0`) inline with exact register allocation (`ebx`, `esi`, `edi`).
 */

class CGameObject;

extern unsigned int g_nObjTypeMask;
extern unsigned int g_nObjTypeShift;
extern unsigned int g_nObjDeletedMask;
extern unsigned int g_nObjCharFlagMask;
extern unsigned int g_nObjNonCharIndexMask;
extern unsigned int g_nObjNonCharIndexShift;
extern unsigned int g_nObjCharIndexMask;
extern unsigned int g_nObjCharIndexShift;

class CGameObjectArray
{
public:
    CGameObject** m_ppArray;
    unsigned int m_nCharArraySize;
    unsigned int m_nNonCharArraySize;

    unsigned char GetGameObject(unsigned int* pObjectId, CGameObject** ppOutObject);
};

unsigned char CGameObjectArray::GetGameObject(unsigned int* pObjectId, CGameObject** ppOutObject)
{
    unsigned int nIndex;
    if ((*pObjectId) & g_nObjCharFlagMask)
    {
        nIndex = ((*pObjectId) & g_nObjCharIndexMask) >> g_nObjCharIndexShift;
    }
    else
    {
        nIndex = ((*pObjectId) & g_nObjNonCharIndexMask) >> g_nObjNonCharIndexShift;
    }

    if ((((*pObjectId) & g_nObjTypeMask) >> g_nObjTypeShift) == 7)
    {
        nIndex = 0;
    }

    *ppOutObject = 0;

    if (!((*pObjectId) & g_nObjCharFlagMask))
    {
        nIndex += m_nCharArraySize;
    }

    if (((*pObjectId) & g_nObjCharFlagMask) && nIndex >= m_nCharArraySize)
    {
        return 1;
    }

    if (!((*pObjectId) & g_nObjCharFlagMask) && nIndex >= m_nNonCharArraySize + m_nCharArraySize)
    {
        return 2;
    }

    if ((*pObjectId) & g_nObjDeletedMask)
    {
        return 3;
    }

    *ppOutObject = m_ppArray[nIndex];
    return 0;
}
