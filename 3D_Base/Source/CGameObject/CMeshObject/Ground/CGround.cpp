#include "CGround.h"
#include "MathUtility.h"
#include <algorithm>
#include "Collision/CollisionManager/CollisionManager.h"
namespace 
{
	//ボックスのサイズ
	D3DXVECTOR3 Box = D3DXVECTOR3(10.5f, 1.f, 7.7f);
	static constexpr float Stage_ScaleX = 5.0f;   // X方向範囲倍率
	static constexpr float Stage_ScaleZ = 4.0f;	  // Z方向範囲倍率
	static constexpr float Stage_Offset = 0.5f;	  // Z端微調整
}
//コンストラクタ
CGround::CGround()
{
	//座標
	m_vPosition = D3DXVECTOR3(0.f, 1.f, 11.f);
	//サイズ
	m_vScale = D3DXVECTOR3(1.5f, 1.0f, 1.5f);
	//ボックスの当たり判定
	m_pCollider = CreateCollider::CreateBox(
		Box, this, CollisionBase::Ground);
}
//デストラクタ
CGround::~CGround()
{
	CollisionManager::GetInstance()->Unregister(m_pCollider);
}
//画像を設定
void CGround::LoadData()
{
	//メッシュを接続
	AttachMesh(*CMeshManager::GetStatic("Ground"));
}
//ステージの移動制限
void CGround::Update()
{
	CStaticMeshObject::Update();
}
void CGround::OnCollision(CollisionBase* pCollider)
{
};

