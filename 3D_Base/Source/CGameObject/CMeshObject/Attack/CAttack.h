#pragma once
#include "CMeshObject/CStaticMeshObject.h"
#include "Asset/Effect/CEffect.h"
#include "Global.h"
#include "CUIObject/Score/CScoreManager.h"	//スコアマネージャークラス
class CBuff;
/********************************************************************************
*    攻撃クラス
**/
class CAttack
	:public CStaticMeshObject, public CollisionListener
{
public:
	//コンストラクタ
	CAttack();
	//デストラクタ
	~CAttack()override;
	//動作関数
	virtual void Update() override;
	//描画関数
	virtual void Draw(const CCamera* pCamera) override;
	//攻撃入力
	bool        AttackInput(int ID);
	//攻撃タイプを取得
	int		    AttackType()const { return m_Attack; }
	//プレイヤーの座標と方向を取得
	void PlayerPos(
		const D3DXVECTOR3& Pos, const D3DXVECTOR3& Rot);
	//スコア取得
	void SetScore(CScoreManager* pScore);
	//バフを取得
	void SetBuff( CBuff* pBuff ) { m_pBuff = pBuff; };
protected:
	//当たり判定
	void OnCollision(CollisionBase* pCollider) override;
	// 攻撃共通処理
	void AttackCommon(
		CEffect::enList Type, enType Attack, float RomX);
	// 攻撃方向を計算
	void AttackDirection();
	//エフェクトの回転座標
	D3DXVECTOR3 GetEffectRotation() const;
protected:
	enType		m_Attack;			//攻撃の種類
protected:
	D3DXVECTOR3	m_Direction;		// 移動方向
	D3DXVECTOR3 m_EffectPos;	    // エフェクトの出現位置（正面1.0f手前）
	D3DXVECTOR3 m_PlayerPos;	    // プレイヤーの位置

	float		   m_Time;		    //表示する時間
	float		   m_Rot;		    //エフェクトの向き
	::EsHandle     m_Effect;	    //エフェクトハンドル
	CScoreManager* m_pScore;		//スコアポインタ
	int            m_ID;			//ID取得
	bool           m_Hit;			//当たったか
	CBuff*		   m_pBuff;			//バフのポインタ
};


