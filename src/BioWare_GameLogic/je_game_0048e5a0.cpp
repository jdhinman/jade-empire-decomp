// Function: je_game_0048e5a0
// Address:  0x0048e5a0 (300 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:48:11.269Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e5a0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandInsertString in BioWare_GameLogic.cpp implements the NWScript InsertString(string sDestination, string sString, int nPosition) VM command handler.
 * 
 * Parameters:
 * - nCommandId (int): VM command identifier (unused).
 * - nParameters (int): argument count passed by the script VM (unused).
 * 
 * Data Structures:
 * - CExoString (12 bytes): string buffer pointer (+0x0), buffer length (+0x4), and string length (+0x8), with non-trivial constructor and destructor tracked by SEH.
 * - CAppManager::m_pVirtualMachine (+0x9c): pointer to the active CVirtualMachine instance accessed through g_pAppManager.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs local CExoString sString (EH state 0) and CExoString sDestination (EH state 1).
 * 2. Pops three arguments from the VM stack in order: sDestination (string), sString (string), and nPosition (int). If any pop fails, destroys both strings and returns -100 (stack underflow error).
 * 3. Calls sDestination.Insert(sString, nPosition) to insert sString into sDestination at index nPosition in place.
 * 4. Pushes the modified sDestination back onto the VM stack via StackPushString; returns -99 (stack overflow error) on failure, or 0 on success.
 * 
 * Codegen:
 * Separate early-return if statements for each StackPop call keep the -100 error epilogue inline before Insert() rather than sinking it to the function tail under MSVC 7.1 /O2 /EHsc.
 */

#include <stddef.h>

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;

    CExoString();
    ~CExoString();
    void Insert(const CExoString& sString, int nPosition);
};

class CVirtualMachine
{
public:
    int StackPopInteger(int* pValue);
    int StackPopString(CExoString* pString);
    int StackPushString(const CExoString& sString);
};

class CAppManager
{
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands
{
public:
    int ExecuteCommandInsertString(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandInsertString(int nCommandId, int nParameters)
{
    CExoString sString;
    CExoString sDestination;
    int nPosition;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopString(&sDestination))
        return -100;
    if (!pVM->StackPopString(&sString))
        return -100;
    if (!pVM->StackPopInteger(&nPosition))
        return -100;

    sDestination.Insert(sString, nPosition);
    if (!pVM->StackPushString(sDestination))
        return -99;

    return 0;
}
