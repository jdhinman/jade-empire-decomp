// Function: je_crt_00519730
// Address:  0x00519730 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:49:19.742Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00519730
/*
 * Notes:
 * Subsystem & Role:
 * FindRegisteredObject() is a thin forwarding wrapper in Engine_Runtime_CRT.cpp that delegates an object-lookup query to the global CExoObjectRegistry singleton (referenced via the global pointer at 0x0076cb00). Its callee (CExoObjectRegistry::LookupEntry) searches an internal ExoBase array for entries matching the supplied 32-bit object identifier.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: 2 stack arguments (8 bytes total), callee cleans stack via ret 0x8, 32-bit integer result returned in EAX.
 * - Parameters:
 *   - nType ([esp+0x4] on entry): integer category/type key forwarded as the first stack argument to LookupEntry.
 *   - oid ([esp+0x8] on entry): 4-byte CExoObjectId value wrapper (unsigned int m_nId) passed by value, whose copy constructor guards against self-assignment (if (this != &rOther) m_nId = rOther.m_nId;).
 * 
 * Algorithm & Side Effects:
 * Constructs a by-value copy of oid directly in the outgoing argument slot on the stack, loads the global CExoObjectRegistry* singleton into ECX, pushes nType, invokes CExoObjectRegistry::LookupEntry(nType, oid), and returns its result in EAX.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) reserves the outgoing 4-byte stack slot for the by-value CExoObjectId parameter using push ecx, inlines the copy constructor directly into [esp] (producing mov eax, esp; lea ecx, [esp+0xc]; cmp eax, ecx; je ...; mov edx, [esp+0xc]; mov [eax], edx), pushes nType, and calls LookupEntry without needing a pop ecx because the __thiscall callee cleans both outgoing stack parameters.
 */

struct CExoObjectId {
    unsigned int m_nId;

    CExoObjectId(const CExoObjectId& rOther) {
        if (this != &rOther) {
            m_nId = rOther.m_nId;
        }
    }
};

class CExoObjectRegistry {
public:
    int LookupEntry(int nType, CExoObjectId oid);
};

extern CExoObjectRegistry* g_pObjectRegistry;

int __stdcall FindRegisteredObject(int nType, CExoObjectId oid) {
    return g_pObjectRegistry->LookupEntry(nType, oid);
}
