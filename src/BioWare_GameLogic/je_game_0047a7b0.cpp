// Function: je_game_0047a7b0
// Address:  0x0047a7b0 (343 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:51:23.744Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a7b0
/*
 * Notes:
 * CSWVirtualMachineCommands::LoadGameDefinedStructure deserializes an NWScript engine-defined structure from a GFF save/resource structure and returns it via an output pointer.
 * 
 * Parameters:
 * - nEngineType ([esp+4]): engine structure type identifier (0 = CGameEffect, 1 = CScriptEvent, 2 = CScriptLocation).
 * - pEngineStructure ([esp+8]): output void** receiving the newly heap-allocated structure instance.
 * - pRes ([esp+12]): CResGFF* resource reader owning the GFF stream.
 * - pStruct ([esp+16]): parent CResStruct* containing the child "GameDefinedStrct" field.
 * 
 * Behavior & Side Effects:
 * 1. Initializes a local CResStruct (index -1) and resolves the nested "GameDefinedStrct" struct via pRes->GetStructFromStruct(&cStruct, pStruct, "GameDefinedStrct").
 * 2. Dispatches on nEngineType in order 0 -> 2 -> 1:
 *    - Type 0: allocates a 0x100-byte CGameEffect(1), stores it into *pEngineStructure, invokes LoadGameEffect(pRes, &cStruct), and returns 1.
 *    - Type 2: allocates a 0x1c-byte CScriptLocation(), stores it into *pEngineStructure, and returns LoadLocation(pRes, &cStruct).
 *    - Type 1: allocates a 0x34-byte CScriptEvent(), stores it into *pEngineStructure, and returns LoadEvent(pRes, &cStruct).
 * 3. Any unrecognized nEngineType returns 0 without modifying *pEngineStructure.
 * 
 * Compiler Codegen Notes:
 * - Uses an if / else if / else if chain (emitting test/cmp/jne rather than a switch sub/dec dispatch).
 * - Under /EHsc, each operator new expression gets a distinct SEH unwind state (0, 1, 2) to free the allocation if the constructor throws, with EDI holding -1 to restore the unwind state before calling the loader method.
 */

struct CResStruct {
    int m_nStructIndex;

    CResStruct() : m_nStructIndex(-1) {}
};

class CResGFF {
public:
    int GetStructFromStruct(CResStruct* pNewStruct, CResStruct* pParentStruct, char* szFieldID);
};

class CGameEffect {
public:
    CGameEffect(int bCreateNewID);
    void LoadGameEffect(CResGFF* pRes, CResStruct* pStruct);

    unsigned char m_pad00[0x100];
};

class CScriptLocation {
public:
    CScriptLocation();
    int LoadLocation(CResGFF* pRes, CResStruct* pStruct);

    unsigned char m_pad00[0x1c];
};

class CScriptEvent {
public:
    CScriptEvent();
    int LoadEvent(CResGFF* pRes, CResStruct* pStruct);

    unsigned char m_pad00[0x34];
};

class CSWVirtualMachineCommands {
public:
    virtual int LoadGameDefinedStructure(int nEngineType, void** pEngineStructure, CResGFF* pRes, CResStruct* pStruct);
};

int CSWVirtualMachineCommands::LoadGameDefinedStructure(int nEngineType, void** pEngineStructure, CResGFF* pRes, CResStruct* pStruct) {
    CResStruct cStruct;
    pRes->GetStructFromStruct(&cStruct, pStruct, "GameDefinedStrct");

    if (nEngineType == 0) {
        CGameEffect* pEffect = new CGameEffect(1);
        *pEngineStructure = pEffect;
        pEffect->LoadGameEffect(pRes, &cStruct);
        return 1;
    } else if (nEngineType == 2) {
        CScriptLocation* pLocation = new CScriptLocation();
        *pEngineStructure = pLocation;
        return pLocation->LoadLocation(pRes, &cStruct);
    } else if (nEngineType == 1) {
        CScriptEvent* pEvent = new CScriptEvent();
        *pEngineStructure = pEvent;
        return pEvent->LoadEvent(pRes, &cStruct);
    }

    return 0;
}
