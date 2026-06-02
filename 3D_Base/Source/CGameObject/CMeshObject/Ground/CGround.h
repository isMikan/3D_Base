#pragma once

#include "CGameObject/CMeshObject/CStaticMeshObject.h"

/*********************************************************
*	地面クラス
**/
class CGround
	: public CStaticMeshObject,public CollisionListener
{
public:
	//コンストラクタ
	CGround();
	//デストラクタ
	virtual ~CGround()override;
	//画像を設定
	void LoadData();
	//ステージの移動制限
	void Update();

	void OnCollision(CollisionBase* pCollider)override;

};