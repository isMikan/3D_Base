#include "CPlayer.h"
#include "Asset/CXInput/CXInput.h"
#include "MathUtility.h"
#include "Collision/CreateCollider/CreateCollider.h"
#include "Collision/CollisionManager/CollisionManager.h"
#include <algorithm>

namespace
{
	//カプセルのサイズ
	float radius = 0.5f;
	float height = 0.7f;

	constexpr float TimeSpeed = 0.1f;	//経過速度
	constexpr float MaxTime   = 10.f;   //指定時間
}
//コンストラクタ
CPlayer::CPlayer()
	: m_pAttack			( std::make_unique<CAttack>() )
	, m_pBuff           ( std::make_unique<CBuff>() )
	, m_MoveState		( enMoveState::Idle )
	, m_Invincible      ( false )
	, m_StateTime		( 0.f )
	, m_ID				( 0 )
{	
	//カプセルの当たり判定
	m_pCollider = CreateCollider::CreateCaupsule(
		radius, height, this, CollisionBase::Player);
	//バフを取得
	m_pAttack->SetBuff(m_pBuff.get());
}
//デストラクタ
CPlayer::~CPlayer()
{
	CollisionManager::GetInstance()->Unregister(m_pCollider);
}
//動作関数
void CPlayer::Update()
{
	//コントローラー操作
	Controller();
	//攻撃処理
	Attack();
	//アニメーション処理
	Anime();
	//ダウン状態から無敵
	DownState();
	//バフの処理
	BuffUpdate();
	//効果時間更新
	m_pBuff->Update(m_vPosition);
	CCharacter::Update();
}
//描画関数
void CPlayer::Draw(
	const CCamera* pCamera)
{
	CCharacter::Draw(pCamera);
}

//コントローラー操作
void CPlayer::Controller()
{
	//ダイレクト操作
	CXInput* pPad = CXInput::GetInstance(m_ID); // 1Pコントローラー

	if (pPad && pPad->Update())
	{
		//ダウン状態じゃない場合
		if (m_MoveState == Down)
		{
			return;
		}
		float LX = static_cast<float>(pPad->GetLThumbX()) / 32767.0f;
		float LY = static_cast<float>(pPad->GetLThumbY()) / 32767.0f;

		// デッドゾーン処理
		const float DEAD_ZONE
			= static_cast<float>(XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE) / 32767.0f;
		if (fabs(LX) < DEAD_ZONE) LX = 0.0f;
		if (fabs(LY) < DEAD_ZONE) LY = 0.0f;

		// 入力方向にそのまま動く（Z軸反転なし）
		D3DXVECTOR3 moveDir(LX, 0.0f, LY);

		float len = D3DXVec3Length(&moveDir);
		if (len > 0.01f) {
			D3DXVec3Normalize(&moveDir, &moveDir);

			// 入力方向に回転
			m_vRotation.y = atan2f(moveDir.x, moveDir.z) + D3DX_PI;

			// 移動
			m_vPosition += moveDir * m_Speed;
			m_MoveState = enMoveState::Walk;	//移動状態
		}
		else
		{
			m_MoveState = enMoveState::Idle;    //待機状態
		}

	}

}
//アニメーション処理
void CPlayer::Anime()
{
	// 現在の攻撃タイプを取得
	int attack = m_pAttack->AttackType();
	// 次に再生するアニメーション番号
	// （現在のアニメーションを初期値にする）
	int No = m_AnimNo;
	// アニメーション開始時間
	double StartTime = 0.0f;

	// 移動状態によるアニメーション
     // アニメーションテーブル（移動状態ごとにデータを管理）
     // [0] = アニメーション番号
     // [1] = 再生速度
     static const float AnimeTable[3][2] =
     {
         { 1, 0.01f }, // Idle（待機）
         { 4, 0.05f }, // Walk（移動）
         { 0, 0.05f }, // Down（ダウン）
     };
     // enum値をそのままインデックスとして使用
     int index   = (int)m_MoveState;
     // テーブルから値を取得して反映
     No          = (int)AnimeTable[index][0];
     m_AnimSpeed =      AnimeTable[index][1];
	 
	 // 攻撃タイプによるアニメーション設定
	 // 攻撃用アニメーションテーブル
	 // [0] = アニメーション番号
	 // [1] = 再生速度
	 // [2] = 再生開始時間（モーション途中再生用）
	 static const float AttackTable[][3] =
	 {
		 {3, 0.02f, 0.f},   // A攻撃
		 {2, 0.01f, 0.f},   // B攻撃
		 {2, 0.01f, 0.5f},  // X攻撃（途中再生）
		 {3, 0.03f, 0.5f},  // Y攻撃（途中再生）
	 };

	 // 攻撃状態がある場合のみ適用
	 if (attack != enType::None)
	 {
		 // enum値をインデックスとして利用
		 int AttackIndex = (int)attack;
		 // テーブルから取得して上書き
		 No          = (int)AttackTable[AttackIndex][0];
		 m_AnimSpeed = AttackTable[AttackIndex][1];
		 StartTime   = AttackTable[AttackIndex][2];
	 }
    // アニメーション更新
	Animation(No, StartTime);
}

//攻撃処理
void CPlayer::Attack()
{
	//ダウン状態の場合
	if (m_MoveState == enMoveState::Down)
	{
		return;
	}
	//プレイヤーの座標を取得
	m_pAttack->PlayerPos(m_vPosition, m_vRotation);
	// 攻撃入力
	m_pAttack->AttackInput(m_ID);
	// 攻撃の更新（座標は固定）
	m_pAttack->Update();
}

//攻撃を受けた場合の処理
void CPlayer::DownState()
{
	//ダウン状態
	if (m_MoveState == enMoveState::Down
		&&UpdateTimer(m_StateTime, TimeSpeed, MaxTime))
	{
		m_Invincible = true;	         //無敵状態にする
		m_MoveState = enMoveState::Idle; //移動状態
	}
	//無敵状態の場合
	if (m_Invincible == true
		&&UpdateTimer(m_StateTime, TimeSpeed, MaxTime))
	{
		m_Invincible = false;	//無敵状態解除
	}
}

//バフの処理
void CPlayer::BuffUpdate()
{
	//Y状態の場合
	if (m_pBuff->GetBuff(enType::Y))
	{
		m_Speed = 0.2f;//速度を上げる
	}
	else
	{
		m_Speed = 0.1f;//元に戻す
	}
}
//無敵やダウン状態の場合
bool CPlayer::Invincible() const
{
	return m_Invincible == true 
		|| m_MoveState == enMoveState::Down;
}
//ダウン状態
void CPlayer::SetDown()
{
	m_MoveState = enMoveState::Down;	//ダウン状態
	m_StateTime = 0.f;					//時間初期化
}
//当たり判定
void CPlayer::OnCollision(CollisionBase* pCollider)
{
		//地面との当たり判定
	if (pCollider->GetTag() == CollisionBase::Ground)
	{
		auto* groundCol = static_cast<CollisionBox*>(pCollider);
		if (!groundCol) return;
		const auto& box = groundCol->GetBox();
		//バフAの時
		if (m_pBuff->GetBuff(enType::A))
		{
			m_vPosition.x
				= Wrap(m_vPosition.x, box.Min.x, box.Max.x);
			m_vPosition.z
				= Wrap(m_vPosition.z, box.Min.z, box.Max.z);
		}
		else
		{
			m_vPosition.x 
				= std::clamp(m_vPosition.x, box.Min.x, box.Max.x);
			m_vPosition.z 
				= std::clamp(m_vPosition.z, box.Min.z, box.Max.z);
		}

		m_vPosition.y = box.Max.y;
	}


}
