#include <egg/math/eggVector.hpp>
#include <egg/math/eggMath.hpp>

using EGG::Vector3f;

struct EnemyPointData {
    Vector3f position;
    float deviation;
};
struct EnemyPoint {
    void** vtable;
    EnemyPointData* data;
    u8* incoming;
    u8* outgoing;
    u8 incomingCount, outgoingCount;
    u8 pad12[2];
    u8 id;
};
struct CourseMap {
    u8 pad[0x10];
    struct Points { EnemyPoint** entries; u16 count; }* enemyPoints;
};
struct BattleConfig {
    u8 pad[0xb70];
    int mode;
    bool isBattle() { return mode == 3 || mode == 9 || mode == 10; }
};
struct Node {
    u8 id;
    Vector3f position;
    float radius;
    u16 count;
    u16* neighbors;
    u16* edges;
};
struct Edge {
    u16 endpoints[2];
    bool degenerate;
    Vector3f direction;
    float length, inverseLength;
    u16 count;
    u16* adjacent;
};
struct BattleGraph {
    u16 nodeCount;
    Node* nodes;
    u16 edgeCount;
    Edge* edges;
};

extern "C" {
BattleGraph* spInstance__Q25Enemy11PathNetwork;
extern BattleConfig* spInstance__Q26System10RaceConfig;
extern CourseMap* spInstance__Q26System9CourseMap;
extern const float lbl_1_rodata_300[];
extern const Vector3f lbl_802A4100;
EnemyPoint* getEnemyPoint__Q26System9CourseMapCFUs(CourseMap*, u16);
void* __construct_new_array(void*, void*, void*, u32, u32);
void __destroy_new_array(void*, void*);
BattleGraph* BattleGraph_construct(BattleGraph*) __attribute__((never_inline));
void BattleGraph_constructNode(Node*);
Node* BattleGraph_destroyNode(Node*, int);
void BattleGraph_constructEdge(Edge*);
Edge* BattleGraph_destroyEdge(Edge*, int);
BattleGraph* BattleGraph_destroy(BattleGraph*, int) __attribute__((never_inline));
Vector3f VEC3_sub(const Vector3f&, const Vector3f&);

void BattleGraph_createInstance() {
    if (!spInstance__Q25Enemy11PathNetwork && spInstance__Q26System10RaceConfig->isBattle()) {
        BattleGraph* graph = (BattleGraph*)::operator new(sizeof(BattleGraph));
        if (graph)
            graph = BattleGraph_construct(graph);
        spInstance__Q25Enemy11PathNetwork = graph;
    }
}

void BattleGraph_destroyInstance() {
    if (spInstance__Q25Enemy11PathNetwork) {
        BattleGraph_destroy(spInstance__Q25Enemy11PathNetwork, 1);
        spInstance__Q25Enemy11PathNetwork = 0;
    }
}

static inline void copyVector(Vector3f& out, const Vector3f& v) {
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
}

static inline EnemyPoint* pointAt(CourseMap* map, u16 i) { return getEnemyPoint__Q26System9CourseMapCFUs(map, i); }
BattleGraph* BattleGraph_construct(BattleGraph* self) {
    // Keep the original constant pool order for the geometry calculations.
    float zero = 0.0f;
    float epsilon = 1.1920928955078125e-7f;
    float empty = -1.0f, distance = 299.0f, scale = 1.9f, minimum = 10.0f, half = 0.5f;
    float infinity = 1.0f / 0.0f;
    CourseMap* map = spInstance__Q26System9CourseMap;
    self->nodeCount = map->enemyPoints ? map->enemyPoints->count : 0;
    self->edgeCount = 0;
    self->nodes = (Node*)__construct_new_array(::operator new[](self->nodeCount * sizeof(Node) + 16),
        (void*)BattleGraph_constructNode, (void*)BattleGraph_destroyNode, sizeof(Node), self->nodeCount);
    for (u16 i = 0; i < self->nodeCount; ++i) {
        EnemyPoint* point = pointAt(map, i);
        self->nodes[i].id = point->id;
        self->nodes[i].radius = point->data->deviation * lbl_1_rodata_300[0];
        const Vector3f& pos = point->data->position;
        float z = pos.z, y = pos.y, x = pos.x;
        self->nodes[i].position.set(x, y, z);
    }
    for (u16 i = 0; i < self->nodeCount; ++i) {
        EnemyPoint* point = pointAt(map, i);
        self->nodes[i].count = point->outgoingCount;
        self->nodes[i].neighbors = new u16[self->nodes[i].count];
        self->nodes[i].edges = new u16[self->nodes[i].count];
        for (u16 j = 0; j < self->nodes[i].count; ++j) {
            u8 id = point->outgoing[j];
            self->nodes[i].neighbors[j] = self->nodeCount;
            for (u16 k = 0; k < self->nodeCount; k++) {
                if (id == self->nodes[k].id) {
                    self->nodes[i].neighbors[j] = k;
                    break;
                }
            }
            u16 neighbor = self->nodes[i].neighbors[j];
            bool found = false;
            for (u16 k = 0; k < i && !found; k++) {
                for (u16 l = 0; l < self->nodes[k].count && !found; l++) {
                    u16 other = self->nodes[k].neighbors[l];
                    if ((i == k && neighbor == other) || (i == other && neighbor == k)) {
                        self->nodes[i].edges[j] = self->nodes[k].edges[l];
                        found = true;
                    }
                }
            }
            if (!found) {
                self->nodes[i].edges[j] = self->edgeCount;
                ++self->edgeCount;
            }
        }
    }
    self->edges = (Edge*)__construct_new_array(::operator new[](self->edgeCount * sizeof(Edge) + 16),
        (void*)BattleGraph_constructEdge, (void*)BattleGraph_destroyEdge, sizeof(Edge), self->edgeCount);
    u16 edge = 0;
    for (u16 i = 0; i < self->nodeCount; ++i) {
        for (u16 j = 0; j < self->nodes[i].count; ++j) {
            if (edge != self->nodes[i].edges[j])
                continue;
            self->edges[edge].endpoints[0] = i;
            self->edges[edge].endpoints[1] = self->nodes[i].neighbors[j];
            Vector3f delta = VEC3_sub(self->nodes[self->nodes[i].neighbors[j]].position, self->nodes[i].position);
            bool small = delta.squaredLength() <= 1.1920928955078125e-7f;
            if (small) {
                self->edges[edge].degenerate = true;
                self->edges[edge].length = 0.0f;
                self->edges[edge].inverseLength = 1.0f / 0.0f;
                copyVector(self->edges[edge].direction, lbl_802A4100);
            } else {
                self->edges[edge].degenerate = false;
                self->edges[edge].length = EGG::Math<float>::sqrt(delta.squaredLength());
                self->edges[edge].inverseLength = 1.0f / self->edges[edge].length;
                copyVector(self->edges[edge].direction, delta);
                self->edges[edge].direction.normalise2();
            }
            self->edges[edge].count = 0;
            for (int end = 0; end < 2; ++end) {
                u16 node = self->edges[edge].endpoints[end];
                for (u16 k = 0; k < self->nodes[node].count; ++k)
                    if (edge != self->nodes[node].edges[k])
                        ++self->edges[edge].count;
            }
            self->edges[edge].adjacent = new u16[self->edges[edge].count];
            u16 n = 0;
            for (int end = 0; end < 2; ++end) {
                u16 node = self->edges[edge].endpoints[end];
                for (u16 k = 0; k < self->nodes[node].count; ++k)
                    if (edge != self->nodes[node].edges[k])
                        self->edges[edge].adjacent[n++] = self->nodes[node].edges[k];
            }
            ++edge;
        }
    }
    return self;
}

void BattleGraph_constructNode(Node*) {}
Node* BattleGraph_destroyNode(Node* self, int deleting) {
    if (self && deleting > 0)
        ::operator delete(self);
    return self;
}

void BattleGraph_constructEdge(Edge*) {}
Edge* BattleGraph_destroyEdge(Edge* self, int deleting) {
    if (self && deleting > 0)
        ::operator delete(self);
    return self;
}

BattleGraph* BattleGraph_destroy(BattleGraph* self, int deleting) {
    if (self) {
        for (u16 i = 0; i < self->edgeCount; ++i)
            ::operator delete[](self->edges[i].adjacent);
        __destroy_new_array(self->edges, (void*)BattleGraph_destroyEdge);
        for (u16 i = 0; i < self->nodeCount; ++i) {
            ::operator delete[](self->nodes[i].neighbors);
            ::operator delete[](self->nodes[i].edges);
        }
        __destroy_new_array(self->nodes, (void*)BattleGraph_destroyNode);
        if (deleting > 0)
            ::operator delete(self);
    }
    return self;
}

u16 BattleGraph_findNode(BattleGraph* self, u8 id) {
    for (u16 i = 0; i < self->nodeCount; ++i)
        if (id == self->nodes[i].id)
            return i;
    return 0;
}

u16 getLinkIndex__Q25Enemy11PathNetworkCFUcUc(BattleGraph* self, int first, int second) {
    for (u16 i = 0; i < self->edgeCount; ++i) {
        int from = self->nodes[self->edges[i].endpoints[0]].id;
        int to = self->nodes[self->edges[i].endpoints[1]].id;
        if ((from == first && to == second) || (from == second && to == first))
            return i;
    }
    return 0;
}
}
