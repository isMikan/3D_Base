#include "CBuff.h"
#include "MathUtility.h"
#include "Asset/SoundManager/CSoundManager.h"
namespace
{
	// フレーム時間（仮定）
	constexpr float DeltaTime = 0.1f;
	// 時間定数
	constexpr float TIME_A = 60.0f;
	constexpr float TIME_B = 35.0f;
	constexpr float TIME_X = 35.0f;
	constexpr float TIME_Y = 10.0f;
	// エフェクトスケール
	const D3DXVECTOR3 EffectScale
		= D3DXVECTOR3(0.4f, 0.4f, 0.4f);
}

CBuff::CBuff()
	: m_Buff(enType::None)
	, m_ID ( 0 )
{
}

CBuff::~CBuff()
{
}

//--------------------------------------
// スコア計算
// ID     : プレイヤーID
// Point  : スコア
//--------------------------------------
int CBuff::CalculatePoint(int ID, int Point)
{
	PlayerImpact& Impact = m_PlayerImpacts[ID];
	// バフによる倍率をかける
	return Point * Impact.Point;
}

//--------------------------------------
// ミス時のスコア取得
//--------------------------------------
int CBuff::MissPoint(int ID)
{
	PlayerImpact& Impact = m_PlayerImpacts[ID];
	return Impact.MissPoint;
}

//--------------------------------------
// バフ適用処理
//--------------------------------------
void CBuff::AppBuff(int ID, int attackType)
{
	//プレイヤーのID取得
	m_ID = ID;

	PlayerImpact& Impact = m_PlayerImpacts[m_ID];

	// テーブルからバフデータ取得
	const auto& data = s_BuffTable[attackType];

	// 既にバフ中なら何もしない
	if (Impact.Time > 0.0f)
	{
		return;
	}
	//// プレイヤーにバフ状態を設定
	if (m_Buff == enType::None)
	{
		m_Buff = data.buff;
	}
	// スコア関連設定
	Impact.Point     = data.addPoint;   // スコア倍率
	Impact.MissPoint = data.missPoint;  // ミス時倍率
	// 効果時間設定
	Impact.Time = data.time;
	// エフェクト設定
	Impact.EffectType = data.effect;
	Impact.EffectTimer = 3.f; // 初回発生までの時間
	// SE再生
	CSoundManager::PlaySE(CSoundManager::enList::SE_Buff);
}

// バフ時間更新処理
void CBuff::Update(D3DXVECTOR3 pos)
{
	PlayerImpact& Impact = m_PlayerImpacts[m_ID];

	// バフが終了していた場合
	if (Impact.Time <= 0.0f)
	{
		return;
	}

	// バフ終了処理
	if (UpdateTimer(Impact.Time, -DeltaTime, 0.f))
	{
		// エフェクト停止
		for (auto e : Impact.ActiveEffects)
		{
			CEffect::Stop(e);
		}

		//バフリセット
		ImpactReset();
	}

	// 3秒ごとに発生
	if (UpdateTimer(Impact.EffectTimer, -DeltaTime, 0.0f))
	{
		::EsHandle newEffect = CEffect::Play(Impact.EffectType, pos);
		CEffect::SetScale(newEffect, EffectScale);
		Impact.ActiveEffects.push_back(newEffect);
		// 次の発生までリセット
		Impact.EffectTimer = 3.0f;
	}
	//--------------------------------------
	// エフェクト追従処理
	//--------------------------------------
	for (auto e : Impact.ActiveEffects)
	{
		CEffect::SetLocation(e, pos);
	}
}
//--------------------------------------
// バフリセット処理
//--------------------------------------
void CBuff::ImpactReset()
{
	PlayerImpact& Impact = m_PlayerImpacts[m_ID];

	// スコア倍率を元に戻す
	Impact.Point = 1;
	Impact.MissPoint = 1;

	Impact.ActiveEffects.clear();
	m_Buff = enType::None;
}

bool CBuff::GetBuff(enType buff) const
{
	return m_Buff == buff;
}

void CBuff::AllReset()
{
	for (auto& pair : m_PlayerImpacts)
	{
		auto& Impact = pair.second;

		// エフェクト全部停止
		for (auto e : Impact.ActiveEffects)
		{
			CEffect::Stop(e);
		}
		Impact.ActiveEffects.clear();

		// 状態リセット
		Impact.Time = 0.0f;
		Impact.Point = 1;
		Impact.MissPoint = 1;
	}

	m_Buff = enType::None;
}

//--------------------------------------
// バフテーブル
//--------------------------------------
const BuffData CBuff::s_BuffTable[] =
{
	// A：ステージ端から端へワープ
	{ CEffect::enList::AppA, TIME_A, 1, 1, enType::A },
	// B：スコア2倍
	{ CEffect::enList::AppB, TIME_B, 2, 1, enType::B },
	// X：ミスしてもスコアが減らない
	{ CEffect::enList::AppX, TIME_X, 1, 0, enType::X },
	// Y：プレイヤーの移動速度上昇
	{ CEffect::enList::AppY, TIME_Y, 1, 1, enType::Y },
};