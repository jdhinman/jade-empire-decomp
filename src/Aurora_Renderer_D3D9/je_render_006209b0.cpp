// Function: je_render_006209b0
// Address:  0x006209b0 (1085 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T00:40:21.497Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006209b0
/*
 * Notes:
 * Shadow-volume degenerate quad generator for Aurora stencil shadow meshes (ShadowMeshNode::BuildShadowEdges, 1,085 B, 333 instructions). Iterates over every triangle face in m_pMesh->m_aFaces and tracks directed edges in a local CExoArrayList<Edge> (openEdges). Whenever an opposite shared edge is found, creates two degenerate connecting triangles (face1, face2) referencing both adjacent face normals and appends them to newFaces, then removes the matched edge from openEdges. If any unmatched open edges remain (non-manifold shadow mesh), formats a warning with the node name, model name, and open-edge count into a 256-byte buffer. Finally appends all generated degenerate shadow faces to m_pMesh->m_aFaces. Modders authoring custom character or prop shadow meshes can use this to understand why non-closed meshes trigger open-edge warnings or silhouette artifacts.
 */

#include <new>
#include "je_common.h"

extern "C" int sprintf(char *buf, const char *fmt, ...);
extern const char g_szOpenEdgeWarn[];

struct Edge {
    int32_t v0;
    int32_t v1;
    int32_t faceIdx;

    bool operator==(const Edge &o) const {
        return (v0 == o.v0 && v1 == o.v1) || (v0 == o.v1 && v1 == o.v0);
    }
};

struct ShadowFace {
    int32_t *m_pVerts;
    int32_t *m_pNorms;
    uint32_t m_pad[6];

    ShadowFace();
    ~ShadowFace();
    ShadowFace &operator=(const ShadowFace &rhs);
};

template <class T>
struct CExoArrayList {
    T *element;
    int32_t num;
    int32_t array_size;

    CExoArrayList() {
        num = 0;
        array_size = 0;
        element = 0;
    }

    CExoArrayList(int32_t s) {
        num = 0;
        array_size = 0;
        element = 0;
        Allocate(s);
    }

    ~CExoArrayList() {
        if (element) {
            delete[] element;
        }
    }

    void Allocate(int32_t s) {
        if (s > array_size) {
            T *newElem = new T[s];
            for (int32_t i = 0; i < num; i++) {
                newElem[i] = element[i];
            }
            if (element) {
                delete[] element;
            }
            element = newElem;
            array_size = s;
        }
    }


    void Add(const T &t) {
        if (num == array_size) {
            Allocate(array_size ? array_size * 2 : 8);
        }
        element[num++] = t;
    }

    int32_t IndexOf(const T &t) const {
        for (int32_t i = 0; i < num; i++) {
            if (element[i] == t) {
                return i;
            }
        }
        return -1;
    }

    void DelIndex(int32_t idx) {
        num--;
        for (int32_t i = idx; i < num; i++) {
            element[i] = element[i + 1];
        }
    }

    void Remove(const T &t) {
        int32_t idx = IndexOf(t);
        DelIndex(idx);
    }

    T &operator[](int32_t idx) {
        return element[idx];
    }
};

struct ModelData {
    uint8_t pad00[0x08];
    char m_szName[0xb8];
    CExoArrayList<const char *> m_aNodeNames;
};

struct SuperModel {
    uint8_t pad00[0x88];
    ModelData *m_pModelData;
};

struct ModelRef {
    ModelData *GetModel();
    SuperModel *GetSuperModel();
};

struct MeshData {
    uint8_t pad00[0x54];
    CExoArrayList<ShadowFace> m_aFaces;
};

struct ShadowMeshNode {
    uint8_t pad00[0x06];
    int16_t m_nNodeIdx;
    ModelRef *m_pModelRef;
    uint8_t pad0c[0x9c];
    MeshData *m_pMesh;

    void sub_006209b0();
};

void ShadowMeshNode::sub_006209b0() {
    CExoArrayList<Edge> openEdges;
    CExoArrayList<ShadowFace> newFaces(0);
    openEdges.num = 0;
    ShadowFace face1;
    ShadowFace face2;

    for (int32_t faceIdx = 0; faceIdx < m_pMesh->m_aFaces.num; faceIdx++) {
        ShadowFace &curFace = m_pMesh->m_aFaces[faceIdx];
        for (int32_t e = 0; e < 3; e++) {
            Edge edge;
            edge.v0 = curFace.m_pVerts[e];
            edge.v1 = curFace.m_pVerts[(e + 1) % 3];
            edge.faceIdx = faceIdx;

            int32_t idx = openEdges.IndexOf(edge);
            if (idx != -1) {
                ShadowFace &otherFace = m_pMesh->m_aFaces[openEdges[idx].faceIdx];
                ShadowFace &thisFace = m_pMesh->m_aFaces[faceIdx];
                face1.m_pVerts[0] = edge.v0;
                face1.m_pVerts[1] = edge.v1;
                face1.m_pVerts[2] = edge.v0;
                face1.m_pNorms[0] = otherFace.m_pNorms[0];
                face1.m_pNorms[1] = thisFace.m_pNorms[0];
                face1.m_pNorms[2] = thisFace.m_pNorms[0];

                face2.m_pVerts[0] = edge.v1;
                face2.m_pVerts[1] = edge.v0;
                face2.m_pVerts[2] = edge.v1;
                face2.m_pNorms[0] = thisFace.m_pNorms[0];
                face2.m_pNorms[1] = otherFace.m_pNorms[0];
                face2.m_pNorms[2] = otherFace.m_pNorms[0];

                newFaces.Add(face1);
                newFaces.Add(face2);
                openEdges.Remove(edge);
            } else {
                openEdges.Add(edge);
            }
        }
    }

    if (openEdges.num != 0) {
        char buf[256];
        const char *nodeName = m_pModelRef->GetModel()
            ? m_pModelRef->GetModel()->m_aNodeNames[m_nNodeIdx]
            : m_pModelRef->GetSuperModel()->m_pModelData->m_aNodeNames[m_nNodeIdx];
        sprintf(buf, g_szOpenEdgeWarn, nodeName, m_pModelRef->GetModel()->m_szName, openEdges.num);
    }

    for (int32_t i = 0; i < newFaces.num; i++) {
        m_pMesh->m_aFaces.Add(newFaces[i]);
    }
}
