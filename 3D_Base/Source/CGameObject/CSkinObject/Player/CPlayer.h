#pragma once
#include "CMeshObject/Attack/CAttack.h"    //攻撃クラス
#include "CSkinObject/CCharacter.h"
#include "Global.h"
#include "CBuff/CBuff.h"	
/********************************************************************************
* プレイヤークラス
**/
class CPlayer
	: public CCharacter,public CollisionListener
	//キャラクタークラスを継承.
{
public:
	// プレイヤーの状態
	enum enMoveState
	{
		Idle = 0,		// 待機状態
		Walk,		    // 移動状態
		Down,			// ダウン状態
	};
public:
	//コンストラクタ
	CPlayer();
	//デストラクタ
	virtual ~CPlayer() override;
	//動作関数
	virtual void Update() override;
	//描画関数
	virtual void Draw(
		const CCamera* pCamera ) override;
	// 攻撃を取得
	CAttack* GetAttack() const { return m_pAttack.get(); }
	//バフを生成
	CBuff* GetBuff() const { return m_pBuff.get(); }
public:
	//無敵やダウン状態の場合
	bool Invincible() const;
	//プレイヤーIDの取得
	int  GetID()const{ return m_ID; }
public:
	//バフの処理
	void BuffUpdate();
	//プレイヤーIDの設定
	void SetID(int id) { m_ID = id; }
	//ダウン状態を設定
	void SetDown();
protected:
	//当たり判定
	void OnCollision(
		CollisionBase* pCollider) override;
	//攻撃処理
	void Attack();
	//コントローラー操作
	void Controller();
	//アニメ－ション処理
	void Anime();
	//ダウンや無敵状態の処理
	void DownState();
protected:	//カプセル化
	std::unique_ptr<CBuff>      m_pBuff;		//バフクラス
	std::unique_ptr<CAttack>	m_pAttack;		//攻撃クラス
protected:
	enMoveState	m_MoveState;	//移動状態
	int			m_ID;			//プレイヤーID
	float       m_StateTime;	//状態の開始時間
	bool        m_Invincible;	//無敵状態
	std::shared_ptr<CollisionBase>	m_pCollider;//当たり判定
};