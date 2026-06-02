#include "CRhythm.h"
#include "CGameObject/CSpriteObject/CTIme/CTime.h"
#include "Collision/CollisionManager/CollisionManager.h"
#include "CRhythmData/CRhythmData.h"

namespace 
{
	constexpr float Sphere = 0.5f;		  //スフィアのサイズ
	constexpr float Effect_Time = 1.1f;   // 出現時間から引く
	constexpr float Effect_Scale = 0.45f; // エフェクトのスケール

	constexpr float BaseZ = 5.5f;         // 基準Z座標
	constexpr float Interval = 0.6f;      // 通常の音階間隔
	constexpr float EF_Interval = 1.2f;   // EとFの間の間隔
}
CRhythm::CRhythm()
	: m_State      ( enState::App )
	, m_ActSE      ( false )
	, m_Scale      ( enScale::Max )
	, m_AppTime    ( 0.f )
	, m_Lane	   ( enLane::H )
	, m_LiveTime   ( 0.f )
{
	//スフィアの当たり判定
	m_pCollider = CreateCollider::CreateSphere(
		Sphere,this,CollisionBase::Rhythm);
}
CRhythm::~CRhythm()
{
	CollisionManager::GetInstance()->Unregister(m_pCollider);
}
//動作関数
void CRhythm::Update()
{
	// 現在の経過時間を取得（小数点あり）
	float FrameTime = CTime::GetInstance()->GetFlameTime();
	//音階を取得
	int index = static_cast<int>(m_Scale);
	//出現時間の1秒前に
	bool IsEffectAppTime = FrameTime > m_AppTime - Effect_Time;
	//テーブル取得
	const auto& param = s_RhythmTable[m_ID];

	switch (m_State)
	{
	case CRhythm::App: // 出現前状態
		//リズムの座標設定
		if (index >= 0 && index < enScale::Max)
		{
			m_vPosition.z = ScaleState(index);
		}
		//出現時間の1秒前に一度だけエフェクトを出す
		if (IsEffectAppTime
			&& m_ActEffect == false)
		{
			Effect(param.AppEffect, Effect_Scale);
			m_ActEffect = true;
		}
		// 出現時間を超えたら
		if (FrameTime > m_AppTime)
		{
			// 状態を「出現中」に変更
			m_State = enState::Live;
		}
		break;
	case CRhythm::Live: // 出現中
			// 状態が変わった瞬間のみ処理（毎フレーム鳴らさないため）
			if (!m_ActSE)
			{
				// 音階が有効範囲内かチェック
				if (index >= 0 && index < enScale::Max)
				{
					// 音階に応じたSEを再生
					CSoundManager::PlaySE(CSoundManager::enList(param.SE + index));
					m_ActSE = true;
				}
			}
			// 出現時間からの経過時間を更新
			m_LiveTime = FrameTime - m_AppTime;
		break;
	case CRhythm::Delete: // 削除中
		if (index >= 0 && index < enScale::Max)
		{
			m_vPosition.z = ScaleState(index);
		}
		Effect(param.DeleteEffect, 0.2f);
		m_State = enState::Dead;//音符を削除
		break;
	default:
		break;
	}
	// 親クラスの更新処理（座標更新など）
	CStaticMeshObject::Update();
}
//描画関数
void CRhythm::Draw(
	const CCamera* pCamera)
{
	//音符の出現中の場合
	if (GetState(enState::Live))
	{
		const auto& param = s_RhythmTable[m_ID];
		//色の設定
		m_pMesh->SetAmbient(param.Color);
		CStaticMeshObject::Draw(pCamera);
	}
}

//状態を取得
bool CRhythm::GetState(enState state) const
{
	return (m_State & state) != 0;	
}
void CRhythm::SetOption(
	int pScale, enLane pLane, double pTime)
{
	 m_Scale   = pScale, 
	 m_Lane    = pLane, 
     m_AppTime = pTime; 
}
//エフェクト出現
void CRhythm::Effect(
	CEffect::enList Type,float scale)
{
	//エフェクトを出現
	::EsHandle m_Effect = -1;
	m_Effect = CEffect::Play(Type, m_vPosition);
	// 拡大縮小
	CEffect::SetScale(
		m_Effect, D3DXVECTOR3(scale, scale, scale));
	// プレイヤーの回転に合わせてエフェクト回転
	CEffect::SetRotation(
		m_Effect, D3DXVECTOR3(m_vRotation.x, m_vRotation.y, 0.f));
	// 位置の再設定（Playですでに設定されてるが念のため）
	CEffect::SetLocation(m_Effect, m_vPosition);
}
//リズムを破壊したときの得点
int CRhythm::Point()const
{
	//出現して一秒以内は
	if (m_LiveTime <= 1.5f)
	{
		//SE
		return 3;//ポイントを３
	}
	else
	{
		return 1;//ポイントを１
	}

}
// 音階に応じたZ座標を計算する
// 【設計意図】
// 音楽理論においてE-Fの間は半音であり、
// ＃がないので広く配置している
float CRhythm::ScaleState(int scale)
{
	// 音階ごとのZ座標のオフセット
	float Z_Offset = 0.0f;
	// 音階ごとのZ座標を計算

	for (int i = 0; i < scale; ++i)
	{
		// EとFの間だけ広い間隔、
		if (i == enScale::E)
		{
			Z_Offset += EF_Interval;
		}
		else
		{
			//それ以外は通常間隔
			Z_Offset += Interval;
		}
	}
	// 最終的なZ座標を返す
	return BaseZ + Z_Offset;
}