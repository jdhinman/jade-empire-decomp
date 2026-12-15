// Function: je_anim_004fe1b0
// Address:  0x004fe1b0 (449 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:51:08.570Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fe1b0
/*
 * Notes:
 * CNWSTriggerGeometry::LoadGeometry deserializes a trigger/region polygon's "Geometry" vertex list from a GFF structure, allocates the vertex array, and updates the 2D XY axis-aligned bounding box.
 * 
 * Parameters & Layout:
 * - this (CNWSTriggerGeometry*): m_pVertices (Vector* at +0x04), m_nNumVertices (unsigned int at +0x08), m_fMinX (+0x0C), m_fMaxX (+0x10), m_fMinY (+0x14), m_fMaxY (+0x18).
 * - pRes (CResGFF*), pStruct (CResStruct*): GFF reader and parent struct containing the "Geometry" list.
 * - Vector (12 bytes): float x, y, z with inline zero-initializing default constructor (0x00403360).
 * 
 * Algorithm & Edge Cases:
 * 1. Looks up the "Geometry" CResList via CResGFF::GetList (0x006518B0); returns 0 immediately if absent.
 * 2. Reads m_nNumVertices via CResGFF::GetListCount (0x00651030) and allocates m_pVertices = new Vector[m_nNumVertices] (constructed via __ehvec_ctor under SEH state 0).
 * 3. For each i in [0, m_nNumVertices): fetches element i into cVertexStruct via GetListElement (0x00651090, returning 0 on failure), reads "Vertex" via ReadFieldVECTOR (0x00652220) with default Vector(0,0,0), stores it into m_pVertices[i], and expands m_fMinX/m_fMaxX/m_fMinY/m_fMaxY against vVertex.x and vVertex.y.
 * 4. Returns 1 on success.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) installs an SEH frame for the Vector[] array new expression, dead-store-eliminates the inline Vector() default init on vVertex while preserving both the vVertex and ReadFieldVECTOR return-temporary slots in the 0x34-byte frame, and emits x87 fcomp/fnstsw checks for the four bounding-box updates.
 */

struct Vector
{
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

struct CResStruct
{
    int m_nStructIndex;

    CResStruct() : m_nStructIndex(-1) {}
};

struct CResList
{
    int m_nListIndex;
    int m_nListData;

    CResList() : m_nListIndex(-1), m_nListData(-1) {}
};

class CResGFF
{
public:
    int GetList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    unsigned int GetListCount(CResList* pList);
    int GetListElement(CResStruct* pStruct, CResList* pList, unsigned int nIndex);
    Vector ReadFieldVECTOR(CResStruct* pStruct, const char* szLabel, int& bSuccess, const Vector& vDefault);
};

class CNWSTriggerGeometry
{
public:
    unsigned char m_pad00[4];
    Vector* m_pVertices;
    unsigned int m_nNumVertices;
    float m_fMinX;
    float m_fMaxX;
    float m_fMinY;
    float m_fMaxY;

    int LoadGeometry(CResGFF* pRes, CResStruct* pStruct);
};

int CNWSTriggerGeometry::LoadGeometry(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cVertexStruct;
    int bSuccess;
    CResList cGeometryList;

    if (!pRes->GetList(&cGeometryList, pStruct, "Geometry"))
    {
        return 0;
    }

    m_nNumVertices = pRes->GetListCount(&cGeometryList);
    m_pVertices = new Vector[m_nNumVertices];

    for (unsigned int i = 0; i < m_nNumVertices; i++)
    {
        if (!pRes->GetListElement(&cVertexStruct, &cGeometryList, i))
        {
            return 0;
        }

        Vector vVertex;
        vVertex = pRes->ReadFieldVECTOR(&cVertexStruct, "Vertex", bSuccess, Vector());
        m_pVertices[i] = vVertex;

        if (vVertex.x < m_fMinX)
        {
            m_fMinX = vVertex.x;
        }
        if (vVertex.x > m_fMaxX)
        {
            m_fMaxX = vVertex.x;
        }
        if (vVertex.y < m_fMinY)
        {
            m_fMinY = vVertex.y;
        }
        if (vVertex.y > m_fMaxY)
        {
            m_fMaxY = vVertex.y;
        }
    }

    return 1;
}
