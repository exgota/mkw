// The enemy points of the course as a network: every point is a node, every connection between two points a link.
// Only exists in battles.
#pragma once

#include <rk_types.h>

#include <egg/math/eggVector.hpp>

namespace Enemy {

class PathNetwork {
public:
  struct Node {
    u8 id; // 0x00, id of the enemy point
    EGG::Vector3f position; // 0x04
    f32 radius;             // 0x10
    u16 linkCount;          // 0x14
    u16* neighbours;        // 0x18, node at the other end of each link
    u16* links;             // 0x1c
  };
  static_assert(sizeof(Node) == 0x20);

  struct Link {
    u16 from;                // 0x00, node index
    u16 to;                  // 0x02
    bool isPoint;            // 0x04, both nodes are at the same place
    EGG::Vector3f direction; // 0x08, unit vector
    f32 length;              // 0x14
    f32 inverseLength;       // 0x18
    u16 neighbourCount;      // 0x1c
    u16* neighbours;         // 0x20, links that share a node with this one
  };
  static_assert(sizeof(Link) == 0x24);

  /// Index of the link between two enemy points.
  u16 getLinkIndex(u8 fromId, u8 toId) const;

  static PathNetwork* spInstance;

  u16 mNodeCount; // 0x00
  Node* mNodes;   // 0x04
  u16 mLinkCount; // 0x08
  Link* mLinks;   // 0x0c
};
static_assert(sizeof(PathNetwork) == 0x10);

} // namespace Enemy
