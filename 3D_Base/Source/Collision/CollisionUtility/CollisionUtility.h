#pragma once
#include "Collision/CollisionBase/CollisionBase.h"
#include "Collision/CollisionBase/Collider/Box/CollisionBox.h"
#include "Collision/CollisionBase/Collider/Capsule/CollisionCapsule.h"
#include "Collision/CollisionBase/Collider/Sphere/CollisionSphere.h"

//--------------------------------------
// コリジョン判定用ユーティリティクラス
// 各コリジョン形状同士の当たり判定を行う
//--------------------------------------
class CollisionUtility
{
public:
    // 球同士
    static bool SphereToSphere(
        const CollisionBase* sA,
        const CollisionBase* sB);
    //カプセルと球
    static bool CapsuleToSphere(
        const CollisionBase* cA,
        const CollisionBase* sA);
    // カプセルとボックス
    static bool CapsuleToAABB(
        const CollisionBase* cA,
        const CollisionBase* bA);
};