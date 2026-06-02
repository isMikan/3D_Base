#include "CAttack.h"
#include "Asset/CXInput/CXInput.h"
#include "Asset/SoundManager/CSoundManager.h"
#include "CAttackData.h"
#include "Collision/CollisionManager/CollisionManager.h"
#include "CGameObject/CSkinObject/Player/CPlayer.h"//プレイヤークラス
#include "CGameObject/CMeshObject/Rhythm/CRhythm.h"//リズムクラス
namespace 
{
	// --- 状態管理 ---
	constexpr float Duration = 0.5f; // 攻撃の表示時間（秒）
	constexpr float ColliderSize = 0.6f; // 攻撃の当たり判定の範囲

	// --- 非表示座標 ---
	 const D3DXVECTOR3 HidePos 
		= D3DXVECTOR3(-1000.f, -1000.f, -110.f);

	// --- エフェクト関連 ---
	 const D3DXVECTOR3 EffectScale
		= D3DXVECTOR3(0.2f, 0.2f, 0.2f);
	 constexpr float EffectSpeed = 0.9f;

	// --- 位置オフセット ---
	 constexpr float AttackForward = 1.2f; // 当たり判定位置
	 constexpr float EffectForward = 0.7f; // エフェクト位置
    // 高さ補正
	 const D3DXVECTOR3 EffectHeight = D3DXVECTOR3(0.f, 0.5f, 0.f);;
	// --- 初期方向ベクトル ---
	 const D3DXVECTOR3 BaseDirection = D3DXVECTOR3(0.f, 0.5f, -1.f);
}
//コンストラクタ
CAttack::CAttack()
	: m_Attack      ( enType::None )
	, m_Direction   ( 0.f,0.f,0.f )
	, m_EffectPos   ( HidePos )
	, m_PlayerPos   ( HidePos )
	, m_Time        ( 0.f )
	, m_Rot         ( 0.f )
	, m_Effect		( -1 )
	, m_ID			( 0 )
	, m_pScore		( nullptr )
	, m_Hit			( false )
	, m_pBuff		( nullptr )
{
	//スフィアの当たり判定
	m_pCollider = CreateCollider::CreateSphere(
		ColliderSize,this,CollisionBase::Attack);
}
//デストラクタ
CAttack::~CAttack()
{
	m_pScore = nullptr;
	m_pBuff = nullptr;
	CollisionManager::GetInstance()->Unregister(m_pCollider);
}
//動作関数
void CAttack::Update()
{
	// --- 攻撃中処理 ---
	if (m_Attack != enType::None)
	{
		// プレイヤー回転に応じて方向を更新
		AttackDirection();
		// エフェクト追従
		if (m_Effect >= 0)
		{
			CEffect::SetLocation(m_Effect, m_EffectPos);
			CEffect::SetRotation(m_Effect, GetEffectRotation());
		}
		// タイマー更新
		m_Time -= 1.f;
		if (m_Time <= 0.f)
		{
			//攻撃終了
			m_Attack = enType::None;
		}
	}
	// --- 非攻撃時処理 ---
	else
	{
		if (m_Effect >= 0)
		{
			CEffect::Stop(m_Effect);
			m_Effect = -1;
		}
		// 見えない位置へ退避
		m_vPosition = HidePos;
	}
	CStaticMeshObject::Update();
}
//描画関数
void CAttack::Draw(
	const CCamera* pCamera)
{
	if (m_Attack != enType::None) 
	{
		CStaticMeshObject::Draw(pCamera);
	}
}
// 攻撃入力受付
bool CAttack::AttackInput(int ID)
{
	if (m_Attack != enType::None)
	{
		return false;
	}
	//プレイヤーのID設定
	m_ID = ID;
	CXInput* pPad = CXInput::GetInstance(ID);

	for (const auto& data : s_AttackTable)
	{
		if (pPad->IsDown(data.padKey, true))
		{
			//攻撃共通処理
			AttackCommon(data.effect, data.type, data.rot);
			//SE
			CSoundManager::PlaySE(data.sound);
			return true;
		}
	}
	return false;
}
//プレイヤーの座標と方向を取得
void CAttack::PlayerPos(
	const D3DXVECTOR3& Pos, const D3DXVECTOR3& Rot)
{
	m_PlayerPos = Pos;
	m_vRotation = Rot;
}
//スコアを取得
void CAttack::SetScore(CScoreManager* pScore)
{
	m_pScore = pScore;
}
// 攻撃共通処理
void CAttack::AttackCommon(
	CEffect::enList Type, 
	enType Attack,float RotX)
{
	// 攻撃開始時だけリセット
	m_Hit = false;

	//攻撃をしていない場合は無視
	if (m_Attack != enType::None)
	{
		return;
	}
	    // 表示時間
	m_Time = FPS * Duration;     
	//攻撃を設定
	m_Attack = Attack;		
	//エフェクトの向き
	m_Rot = D3DXToRadian(RotX);				
	// 攻撃方向更新
	AttackDirection();
	// エフェクト生成
	m_Effect = CEffect::Play(Type, m_EffectPos);
	//エフェクトのサイズ
	CEffect::SetScale(m_Effect, EffectScale);
	//エフェクト回転
	CEffect::SetRotation(m_Effect, GetEffectRotation());
	// 位置の再設定
	CEffect::SetLocation(m_Effect, m_EffectPos);
	CEffect::SetSpeed(m_Effect,EffectSpeed);
}
// 攻撃方向を計算
void CAttack::AttackDirection()
{
	D3DXMATRIX RotY;
	// 基本方向ベクトルを回転
	m_Direction = BaseDirection;
	D3DXMatrixRotationY(&RotY, m_vRotation.y);
	D3DXVec3TransformCoord(&m_Direction, &m_Direction, &RotY);

// 当たり判定位置
	m_vPosition 
		= m_PlayerPos + m_Direction * AttackForward;
	// エフェクト表示位置
	m_EffectPos = m_PlayerPos
		+ m_Direction * EffectForward + EffectHeight;
}
//エフェクト回転座標
D3DXVECTOR3 CAttack::GetEffectRotation() const
{
	return D3DXVECTOR3(m_vRotation.x + m_Rot,
		m_vRotation.y + D3DXToRadian(90.0f), 0.f);
}
//当たり判定
void CAttack::OnCollision(CollisionBase* pCollider)
{
	if (m_Hit) return;//当たっている場合無視
	//ダウン状態になったら無視
	if (m_Attack == enType::None) return;

	switch (pCollider->GetTag())
	{
	case CollisionBase::Player://プレイヤーと当たった場合
	{
		auto* player = dynamic_cast<CPlayer*>(pCollider->GetListener());
		//プレイヤーが無敵の場合
		if (!player || player->Invincible()) break;
		//ID取得
		int targetID = player->GetID(); // 受けた側
		int attackerID = m_ID;          // 攻撃した側
		//自分殴り防止
		if (attackerID == targetID) break;
		if (m_pScore)
		{
			// スコア増加（攻撃側）
			m_pScore->AddScore(
				attackerID, m_pScore->GetCombo(attackerID), true);
			// スコア減少（受けた側）
			m_pScore->DropScore(
				targetID, m_pScore->GetCombo(targetID));
		}
		player->SetDown();
	}
	break;
	case CollisionBase::Rhythm:
	{
		//リズムの取得
		auto* rhythm
			= dynamic_cast<CRhythm*>(pCollider->GetListener());
		//リズムが出現中じゃない場合
		if (!rhythm||!rhythm->GetState(CRhythm::Live))break;

		//ポイントを計算
		int Point = m_pBuff->CalculatePoint(m_ID, rhythm->Point());
		//ミスポイント
		int MissPoint = m_pBuff->MissPoint(m_ID);

		//リズムと攻撃タイプが同じの場合
		if (m_Attack == rhythm->GetID())
		{
			//スコアを加算
			m_pScore->AddScore(m_ID, Point);
			//リズムを削除
			rhythm->SetState(CRhythm::Delete);
			//バフ適用
			m_pBuff->AppBuff(m_ID,(int)m_Attack);
		}
		else
		{
			//スコアを削除
			m_pScore->DropScore(
				m_ID, MissPoint,true);
		}
	}
	break;
	default:
		break;
	}
	m_Hit = true;//当たった
}