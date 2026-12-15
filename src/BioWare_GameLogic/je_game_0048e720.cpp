// Function: je_game_0048e720
// Address:  0x0048e720 (213 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:23:14.316Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e720
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandObjectToString(int nCommandId, int nParameters) implements the NWScript built-in ObjectToString() command, converting a 32-bit object ID from the virtual machine stack into a lowercase hexadecimal CExoString ("0x%08x").
 * 
 * Parameters & Key Offsets:
 * - this (ecx): CVirtualMachineCommands dispatcher instance (unused in body).
 * - nCommandId, nParameters (stack +0x4, +0x8, ret 0x8): standard NWScript command handler arguments.
 * - g_pClientExoApp + 0x9C (m_pVirtualMachine): pointer to the active CVirtualMachine instance.
 * - CExoString (12 bytes): char* m_sString (+0x0), uint32_t m_nBufferLength (+0x4), int32_t m_nPoolId (+0x8).
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs local CExoString sObjectId under C++ EH unwinding.
 * 2. Pops a uint32_t object ID from the VM stack via CVirtualMachine::StackPopObject(&oidObject). On stack underflow/type mismatch (return 0), destroys sObjectId and returns -100 (0xFFFFFF9C).
 * 3. Formats oidObject into sObjectId using CExoString::Format("0x%08x", oidObject).
 * 4. Pushes sObjectId onto the VM stack via CVirtualMachine::StackPushString(sObjectId). On failure (return 0), destroys sObjectId and returns -99 (0xFFFFFF9D); otherwise destroys sObjectId and returns 0.
 * 
 * Compiler Codegen:
 * Caching CVirtualMachine* pVM in esi reproduces all 56 instructions with exact stack layout (0x10-byte local frame) and shared ~CExoString cleanup before the final branch.
 */

typedef unsigned int uint32_t;
typedef int int32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    ~CExoString();

    void Format(const char* sFormat, ...);
};

class CVirtualMachine {
public:
    int StackPopObject(uint32_t* pOutObjectId);
    int StackPushString(const CExoString& sValue);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
};

extern CClientExoApp* g_pClientExoApp;

class CVirtualMachineCommands {
public:
    int ExecuteCommandObjectToString(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandObjectToString(int nCommandId, int nParameters) {
    CExoString sObjectId;
    uint32_t oidObject;
    CVirtualMachine* pVM = g_pClientExoApp->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }
    sObjectId.Format("0x%08x", oidObject);
    if (!pVM->StackPushString(sObjectId)) {
        return -99;
    }
    return 0;
}
