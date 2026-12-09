// Function: je_game_0047aad0
// Address:  0x0047aad0 (691 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:55:03.030Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047aad0
/*
 * Notes:
 * CServerExoAppInternal::GetEngineStructureProperties (0x0047aad0) inspects an NWScript virtual machine engine structure for the script debugger, allocating name/value CScriptExoString pairs describing its fields.
 * 
 * Parameters & Key Struct Layouts:
 * - nStructureType (int, stack +0x04): Engine structure type identifier (0 = Game Effect, 1 = Script Event, 2 = Script Location).
 * - pStructure (void*, stack +0x08): Pointer to the engine structure instance. When nStructureType == 2, points to CScriptLocation:
 *   - +0x00..+0x08: float m_fX, m_fY, m_fZ (world position)
 *   - +0x0c..+0x14: float orientation vector
 *   - +0x18: unsigned int m_oidArea (area object ID)
 * - pnCount (int*, stack +0x0c): Receives the number of property pairs written.
 * - ppNames (CScriptExoString**, stack +0x10): Output array receiving newly allocated property name strings.
 * - ppValues (CScriptExoString**, stack +0x14): Output array receiving newly allocated property value strings.
 * 
 * Algorithm & Side Effects:
 * 1. If pStructure is null, sets *pnCount = 0 and returns early.
 * 2. For type 0 (Game Effect), sets *pnCount = 1 and allocates one pair: ("Game Effect!", "To Be Defined").
 * 3. For type 1 (Script Event), sets *pnCount = 1 and allocates one pair: ("Script Event!", "To Be Defined").
 * 4. For type 2 (Location), sets *pnCount = 2 and allocates two pairs: ("Area", formatted via "%x" from pLoc->m_oidArea) and ("Position", formatted via "{%f,%f,%f}" from pLoc->m_fX, m_fY, m_fZ).
 * 5. Unrecognized types leave output arrays untouched.
 * 
 * Codegen Details:
 * - Each `new CScriptExoString()` allocates 12 bytes (`operator new(0xc)`) and guards default construction with a distinct C++ EH unwind state (states 0..7) so allocation failures unwind safely.
 * - `CScriptExoString::Format` is a variadic member method (`__cdecl` with `this` pushed first); float arguments promote to 64-bit `double` via x87 `fld`/`fstp QWORD PTR [esp+...]`.
 * - MSVC 7.1 tail-duplicates the EH epilogue for the type 0 and type 1 branches and reuses the `pnCount` parameter slot to hold each temporary `operator new` pointer.
 */

struct CScriptExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CScriptExoString();
    void Format(const char* szFormat, ...);
};

struct CScriptLocation {
    float m_fX;
    float m_fY;
    float m_fZ;
    float m_fOriX;
    float m_fOriY;
    float m_fOriZ;
    unsigned int m_oidArea;
};

struct CServerExoAppInternal {
    void GetEngineStructureProperties(
        int nStructureType,
        void* pStructure,
        int* pnCount,
        CScriptExoString** ppNames,
        CScriptExoString** ppValues);
};

void CServerExoAppInternal::GetEngineStructureProperties(
    int nStructureType,
    void* pStructure,
    int* pnCount,
    CScriptExoString** ppNames,
    CScriptExoString** ppValues)
{
    if (!pStructure) {
        *pnCount = 0;
        return;
    }

    if (nStructureType == 0) {
        *pnCount = 1;
        CScriptExoString* pName = new CScriptExoString();
        CScriptExoString* pValue = new CScriptExoString();
        pName->Format("Game Effect!");
        pValue->Format("To Be Defined");
        ppNames[0] = pName;
        ppValues[0] = pValue;
    } else if (nStructureType == 1) {
        *pnCount = 1;
        CScriptExoString* pName = new CScriptExoString();
        CScriptExoString* pValue = new CScriptExoString();
        pName->Format("Script Event!");
        pValue->Format("To Be Defined");
        ppNames[0] = pName;
        ppValues[0] = pValue;
    } else if (nStructureType == 2) {
        *pnCount = 2;
        CScriptLocation* pLoc = (CScriptLocation*)pStructure;
        CScriptExoString* pAreaName = new CScriptExoString();
        CScriptExoString* pAreaValue = new CScriptExoString();
        pAreaName->Format("Area");
        pAreaValue->Format("%x", pLoc->m_oidArea);
        ppNames[0] = pAreaName;
        ppValues[0] = pAreaValue;

        CScriptExoString* pPosName = new CScriptExoString();
        CScriptExoString* pPosValue = new CScriptExoString();
        pPosName->Format("Position");
        pPosValue->Format("{%f,%f,%f}", pLoc->m_fX, pLoc->m_fY, pLoc->m_fZ);
        ppNames[1] = pPosName;
        ppValues[1] = pPosValue;
    }
}
