// Function: je_render_006228a0
// Address:  0x006228a0 (7790 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-29T01:02:25.976Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006228a0
/*
 * Notes:
 * MdlNode::ProcessSkinSeams is a no-argument x86 thiscall. ECX holds the node and is saved in EDI at entry. The 0x33c local frame contains working lists and scratch transforms. The node has a model at +8, parent at +0xc, translation at +0x10 and a scalar-first quaternion at +0x1c. It gathers skin meshes, composes their ancestor transforms, locks the vertex pool and filters other meshes by distance to their transformed centers. Mesh stride is at +0xb4, position and normal offsets at +0xbc and +0xc0, signed vertex count at +0xec and pool offset at +0xf0. Positions must differ by less than 0.001 on each axis. It averages coincident normals in common space, normalizes the result and rotates it back for each destination. A separate reconstructed seam query handles a second model and can trigger a weight of 1.0 for format bit 0x800. The forward and inverse rotation expressions group cross terms differently, which matters for x87 rounding.
 */

#include <new>

struct Vector {
    float x, y, z;
    const float& X() const { return x; }
    const float& Y() const { return y; }
    const float& Z() const { return z; }
    Vector() : x(0), y(0), z(0) {}
    Vector(float a, float b, float c) : x(a), y(b), z(c) {}
    void Normalize();
    void Set(const Vector& v) {
        x = v.x;
        y = v.y;
        z = v.z;
    }
    void operator+=(const Vector& v) {
        const float& dx = v.x;
        const float& dy = v.y;
        const float& dz = v.z;
        x = dx + x;
        y = dy + y;
        z = dz + z;
    }
};

inline Vector operator+(const Vector& a, const Vector& b) {
    const float& ax = a.x;
    const float& bx = b.x;
    const float& ay = a.y;
    const float& by = b.y;
    const float& az = a.z;
    const float& bz = b.z;
    return Vector(ax + bx, ay + by, az + bz);
}

inline Vector operator-(const Vector& a, const Vector& b) {
    const float& ax = a.x;
    const float& bx = b.x;
    const float& ay = a.y;
    const float& by = b.y;
    const float& az = a.z;
    const float& bz = b.z;
    return Vector(ax - bx, ay - by, az - bz);
}

inline Vector operator/(const Vector& v, float s) {
    if (s != 0) {
        float scale = 1.0f / s;
        const float& vx = v.x;
        const float& vy = v.y;
        const float& vz = v.z;
        return Vector(vx * scale, vy * scale, vz * scale);
    }
    return v;
}
float magnitude(const Vector&);
inline float Absolute(float f) {
    float value = f < 0 ? -f : f;
    return value;
}

struct Quaternion {
    float w, x, y, z;
    const float& X() const { return x; }
    const float& Y() const { return y; }
    const float& Z() const { return z; }
    const float& W() const { return w; }
    __forceinline Vector RotatePoint(const Vector& v) const;
    Quaternion() {
        x = y = z = 0;
        w = 1;
    }
    Quaternion(float a, float b, float c, float d) : w(a), x(b), y(c), z(d) {}
};
Quaternion operator-(const Quaternion&);
__forceinline Quaternion operator*(const Quaternion& local, const Quaternion& parent) {
    float ww = parent.W() * local.W();
    float xx = parent.x * local.x;
    float wz = parent.W() * local.z;
    const float& w = ww - xx - parent.y * local.y - parent.z * local.z;
    float x = parent.W() * local.x + parent.x * local.W() + parent.y * local.z - parent.z * local.y;
    float y = parent.W() * local.y - parent.x * local.z + parent.y * local.W() + parent.z * local.x;
    return Quaternion(w, x, y, wz + parent.x * local.y - parent.y * local.x + parent.z * local.W());
}

// Ancestor transforms and the inverse rotation back to mesh space.
__forceinline Vector RotateNode(const Vector& v, const Quaternion& q) {
    if (q.w == 1.0f || q.w == -1.0f) return v;
    float xx = q.X() * q.X();
    float yy = q.Y() * q.Y();
    float zz = q.Z() * q.Z();
    float xy = q.X() * q.Y();
    float xz = q.X() * q.Z();
    float xw = q.W() * q.X();
    float yz = q.Y() * q.Z();
    float yw = q.W() * q.Y();
    float zw = q.W() * q.Z();
    return Vector((-(yy + zz) * v.X() + (xy - zw) * v.Y() + (yw + xz) * v.Z()) * 2.0f + v.X(),
                  ((xy + zw) * v.X() - (xx + zz) * v.Y() + (yz - xw) * v.Z()) * 2.0f + v.Y(),
                  ((xz - yw) * v.X() - (xx + yy) * v.Z() + (yz + xw) * v.Y()) * 2.0f + v.Z());
}

__forceinline Vector operator*(const Vector& v, const Quaternion& q) { return RotateNode(v, q); }

// Forward transforms of mesh centers, vertices and normals group Y and Z differently.
// Changing that grouping can change the rounding at a seam.
__forceinline Vector RotateMesh(const Vector& v, const Quaternion& q) {
    if (q.w == 1.0f || q.w == -1.0f) return v;
    float xx = q.X() * q.X();
    float yy = q.Y() * q.Y();
    float zz = q.Z() * q.Z();
    float xy = q.X() * q.Y();
    float xz = q.X() * q.Z();
    float xw = q.W() * q.X();
    float yz = q.Y() * q.Z();
    float yw = q.W() * q.Y();
    float zw = q.W() * q.Z();
    return Vector((-(yy + zz) * v.X() + (xy - zw) * v.Y() + (yw + xz) * v.Z()) * 2.0f + v.X(),
                  ((yz - xw) * v.Z() - (xx + zz) * v.Y() + (xy + zw) * v.X()) * 2.0f + v.Y(),
                  ((yz + xw) * v.Y() - (xx + yy) * v.Z() + (xz - yw) * v.X()) * 2.0f + v.Z());
}

__forceinline Vector Quaternion::RotatePoint(const Vector& v) const { return RotateMesh(v, *this); }

template <class T> struct List {
    T* data;
    int count, capacity;
    List() {
        count = 0;
        capacity = 0;
        data = 0;
    }
    List(int n) {
        count = 0;
        capacity = 0;
        data = 0;
        Allocate(n);
    }
    ~List() {
        if (data) delete[] data;
    }
    __declspec(noinline) void Allocate(int n) {
        if (n > capacity) {
            T* next = new T[n];
            for (int i = 0; i < count; ++i)
                next[i] = data[i];
            if (data) delete[] data;
            data = next;
            capacity = n;
        }
    }
    T& Get(int i) { return data[i]; }
    T& operator[](int i) { return Get(i); }
    int Count() const { return count; }
    int Capacity() const { return capacity; }
    void Add(const T& v) {
        const int size = count;
        if (size == Capacity()) Allocate(Capacity() ? Capacity() * 2 : 8);
        data[count] = v;
        ++count;
    }
    void Clear() { Resize(0); }
    void Resize(int size) {
        T* old = data;
        capacity = size;
        T* fresh = size > 0 ? new T[size] : NULL;
        data = fresh;
        int n = count > capacity ? capacity : count;
        for (int i = 0; i < n; ++i)
            fresh[i] = old[i];
        if (old) delete[] old;
        count = size;
    }
};

// Layouts include only the fields used by the seam pass.
struct ModelData {
    char reserved[0xb0];
    unsigned int pool;
};
struct MdlNode;
struct Model {
    char reserved[8];
    char name[32];
    MdlNode* root;
    ModelData* GetData();
    void AddRef(Model*);
    void Release(Model*);
};
struct Mesh;
struct MdlNode {
    char reserved[8];
    Model* model;
    MdlNode* parent;
    Vector position;
    Quaternion rotation;
    const Quaternion& GetRotation() const { return rotation; }
    const Vector& GetPosition() const { return position; }
    int CollectMeshes(List<Mesh*>&);
    bool MatchSeam(List<Mesh*>&, Vector&, Quaternion&, Vector&, Vector&, bool);
    void ProcessSkinSeams();
};
struct Mesh : MdlNode {
    char meshInfo[0x1c];
    Vector minimum, maximum;
    float radius;
    Vector center;
    char material[0x44];
    int stride, format, positionOffset, normalOffset;
    char attributes[0x24];
    int weightOffset;
    short vertexCount;
    int offset;
    int GetFormat() const { return format; }
    const Vector& GetCenter() const { return center; }
    Vector& Position(char* pool, int i) {
        return *(Vector*)(pool + offset + i * stride + positionOffset);
    }
    Vector* Normal(char* pool, int i) { return (Vector*)(pool + offset + i * stride + normalOffset); }
};
extern char seamModel[64], seamPart[64], localPart[64];
Model* FindModel(char*);
MdlNode* FindPart(MdlNode*, char*);
char* LockPool(unsigned, unsigned, unsigned, unsigned);
void UnlockPool(unsigned);
extern "C" unsigned strlen(const char*);
extern "C" char* strcpy(char*, const char*);
extern "C" int _stricmp(const char*, const char*);
extern "C" int sprintf(char*, const char*, ...);

// Average coincident normals per mesh, then give each matching mesh equal weight.
bool MdlNode::MatchSeam(List<Mesh*>& meshes, Vector& translation, Quaternion& orientation,
                        Vector& point, Vector& result, bool useRemote) {
    if (!meshes.Count()) return false;
    List<Vector> centers(0), positions(0);
    List<Quaternion> rotations(0);
    int matches = 0;
    Vector position, normal, query = point;
    char* pool = 0;
    for (int i = 0; i < meshes.Count(); ++i) {
        Vector pos;
        Quaternion rot;
        for (MdlNode* p = meshes[i]; p; p = p->parent) {
            pos = pos * p->GetRotation();
            pos = pos + p->GetPosition();
            rot = rot * p->GetRotation();
        }
        if (!useRemote) {
            pos = pos * orientation;
            pos = pos + translation;
            rot = rot * orientation;
        } else {
            query = query * orientation + translation;
        }
        positions.Add(pos);
        rotations.Add(rot);
        centers.Add(rotations[i].RotatePoint(meshes[i]->GetCenter()) + positions[i]);
    }

    if (meshes.Count() >= 1) {
        unsigned handle = meshes[0]->model->GetData()->pool;
        pool = LockPool(handle, 0, 0, 0x2000);
    }
    Vector total;
    for (int k = 0; k < meshes.Count(); ++k) {
        float radius = magnitude(meshes[k]->maximum - meshes[k]->minimum) * 0.5f;
        if (magnitude(centers[k] - query) > radius * 1.5f) continue;
        Vector sum;
        int count = 0;
        for (int v = 0; v < meshes[k]->vertexCount; ++v) {
            position.Set(meshes[k]->Position(pool, v));
            position = rotations[k].RotatePoint(position) + positions[k];
            Vector delta = position - query;
            if (Absolute(delta.x) < 0.005f && Absolute(delta.y) < 0.005f &&
                Absolute(delta.z) < 0.005f) {
                normal.Set(*meshes[k]->Normal(pool, v));
                sum += RotateMesh(normal, rotations[k]);
                ++count;
            }
        }
        if (count > 0) {
            total += sum / (float)count;
            ++matches;
        }
    }
    if (matches > 0) {
        result = total / (float)matches;
        if (useRemote) result = result * (-orientation);
    }

    if (meshes.Count() >= 1) {
        unsigned handle = meshes[0]->model->GetData()->pool;
        UnlockPool(handle);
    }
    return matches > 0;
}

void MdlNode::ProcessSkinSeams() {
    List<Mesh*> meshes;
    if (!CollectMeshes(meshes)) return;
    char* pool = 0;
    List<Vector*> normals;
    List<Vector> centers(0), positions(0);
    List<Quaternion> rotations(0);
    List<unsigned> indices;
    List<float*> weights;
    Vector point, otherPoint, normal, sum, delta;
    List<Mesh*> otherMeshes;
    Vector translation;
    Quaternion orientation;
    Model* other = 0;
    MdlNode* remote = 0;
    MdlNode* local = 0;
    bool useRemote = false;
    bool matched = false;
    char error[256], modelName[64], partName[64];

    // Collect the second model and its attachment transform.
    if (strlen(seamModel)) {
        strcpy(modelName, seamModel);
        other = FindModel(modelName);
        if (!other)
            sprintf(error, "WARNING: Skinstump Model %s was not found!\n", seamModel);
        else {
            other->AddRef(model);
            other->root->CollectMeshes(otherMeshes);
        }
    }
    if (strlen(localPart) && _stricmp(localPart, "NULL")) {
        strcpy(partName, localPart);
        MdlNode* found = FindPart(model->root, partName);
        local = found;
        if (!local)
            sprintf(error, "WARNING: Node %s was not found on model %s!\n", localPart, model->name);
        else
            for (MdlNode* p = found; p; p = p->parent) {
                translation = translation * p->GetRotation();
                translation = translation + p->GetPosition();
                orientation = orientation * p->GetRotation();
            }
    }
    if (other && strlen(seamPart) && _stricmp(seamPart, "NULL")) {
        strcpy(partName, seamPart);
        MdlNode* found = FindPart(other->root, partName);
        remote = found;
        if (!remote)
            sprintf(error, "WARNING: Node %s was not found on model %s!\n", seamPart, model->name);
        else {
            useRemote = true;
            for (MdlNode* p = found; p; p = p->parent) {
                translation = translation * p->GetRotation();
                translation = translation + p->GetPosition();
                orientation = orientation * p->GetRotation();
            }
        }
    }

    // Cache root-space transforms and centers for the proximity test.
    int i;
    for (i = 0; i < meshes.Count(); ++i) {
        Vector pos;
        Quaternion rot;
        for (MdlNode* p = meshes[i]; p; p = p->parent) {
            pos = pos * p->GetRotation();
            pos = pos + p->GetPosition();
            rot = rot * p->GetRotation();
        }
        positions.Add(pos);
        rotations.Add(rot);
        centers.Add(rotations[i].RotatePoint(meshes[i]->GetCenter()) + positions[i]);
    }

    if (meshes.Count() >= 1) {
        unsigned handle = meshes[0]->model->GetData()->pool;
        pool = LockPool(handle, 0, 0, 0x2000);
    }

    for (i = 0; i < meshes.Count(); ++i) {
        for (int j = 0; j < meshes[i]->vertexCount; ++j) {
            const Vector* pointPtr =
                (Vector*)(pool + meshes[i]->offset + meshes[i]->stride * j + meshes[i]->positionOffset);
            point.Set(*pointPtr);
            point = rotations[i].RotatePoint(point) + positions[i];

            // Keep each normal paired with the mesh that owns it.
            normals.Clear();
            indices.Clear();
            weights.Clear();
            Vector* source =
                (Vector*)(pool + meshes[i]->offset + meshes[i]->stride * j + meshes[i]->normalOffset);
            normals.Add(source);
            indices.Add(i);
            normal.Set(*source);
            sum = RotateMesh(normal, rotations[i]);
            if (meshes.Count() > 1) {
                for (int k = 0; k < meshes.Count(); ++k) {
                    if (i == k) continue;
                    Vector extent = meshes[k]->maximum - meshes[k]->minimum;
                    float radius = magnitude(extent) * 0.5f;
                    float distance = magnitude(centers[k] - point);
                    if (distance > radius * 1.5f) continue;
                    for (int v = 0; v < meshes[k]->vertexCount; ++v) {
                        const Vector* otherPointPtr =
                            (Vector*)(pool + meshes[k]->offset + meshes[k]->stride * v +
                                      meshes[k]->positionOffset);
                        otherPoint.Set(*otherPointPtr);
                        otherPoint = rotations[k].RotatePoint(otherPoint) + positions[k];
                        delta = otherPoint - point;
                        if (Absolute(delta.x) < 0.001f && Absolute(delta.y) < 0.001f &&
                            Absolute(delta.z) < 0.001f) {
                            Vector* adjacent =
                                (Vector*)(pool + meshes[k]->offset + meshes[k]->stride * v +
                                          meshes[k]->normalOffset);
                            normals.Add(adjacent);
                            indices.Add(k);
                            normal.Set(*adjacent);
                            sum += RotateMesh(normal, rotations[k]);
                        }
                    }
                }
            }

            if (other && (remote || local)) {
                if (MatchSeam(otherMeshes, translation, orientation, point, sum, useRemote)) {
                    matched = true;
                    if (meshes[i]->GetFormat() & 0x800)
                        weights.Add((float*)(pool + meshes[i]->offset + meshes[i]->stride * j +
                                             meshes[i]->weightOffset));
                } else
                    matched = false;
            }
            if (!matched) {
                if (normals.Count() == 1) continue;
                sum = sum / (float)normals.Count();
            }

            // Return each shared normal to its own mesh space.
            sum.Normalize();
            for (int n = 0; n < normals.Count(); ++n) {
                if (!matched)
                    normal = RotateNode(sum, (-rotations[indices[n]]));
                else
                    normal = RotateNode(sum, (-rotations[i]));
                normals[n]->x = normal.x;
                normals[n]->y = normal.y;
                normals[n]->z = normal.z;
            }
            for (int n = 0; n < weights.Count(); ++n)
                *weights[n] = 1.0f;
        }
    }

    if (meshes.Count() >= 1) {
        unsigned handle = meshes[0]->model->GetData()->pool;
        UnlockPool(handle);
    }
    if (other) other->Release(model);
}
