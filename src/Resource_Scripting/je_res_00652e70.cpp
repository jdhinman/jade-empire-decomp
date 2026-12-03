// Function: je_res_00652e70
// Address:  0x00652e70 (175 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:53:11.227Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652e70
/*
 * Notes:
 * Loads a game resource from a CResRef and resource type ID into a CResLoader instance. It constructs a stack-allocated 0x1c-byte CResFile (guarded by SEH state 0) using pResRef, nResType, the global resource manager pointer, and two zero flags. If CResFile::m_nStatus04 (+0x04) equals -1 (resource not found or failed to open), it destroys resFile (SEH state -1) and returns 0. Otherwise, it resets the loader state via Reset(0, 0), invokes ReadFromFile(&resFile, &nResType) passing the address of both the file handle and the type parameter, saves the result in esi, destroys resFile, and returns the read status. Modders debugging custom resource overrides can hook this entry point to trace resource open and parse results.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

class CResRef;
class CResManager;
extern CResManager* g_pResManager;

class CResFile {
public:
    CResFile(CResRef* pResRef, int32_t nResType, CResManager* pMgr, int32_t nParam4, int32_t nParam5);
    ~CResFile();

    uint32_t m_nField00;
    int32_t m_nStatus04;
    uint32_t m_pad08[5];
};

class CResLoader {
public:
    void Reset(int32_t a1, int32_t a2);
    int32_t ReadFromFile(CResFile* pFile, int32_t* pResType);
    int32_t LoadResource(CResRef* pResRef, int32_t nResType);
};

int32_t CResLoader::LoadResource(CResRef* pResRef, int32_t nResType) {
    CResFile resFile(pResRef, nResType, g_pResManager, 0, 0);
    if (resFile.m_nStatus04 == -1) {
        return 0;
    }
    Reset(0, 0);
    return ReadFromFile(&resFile, &nResType);
}
