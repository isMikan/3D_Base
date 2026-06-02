#pragma once
#include "Asset/Effect/CEffect.h"
/********************************************************************************
* バフ管理クラス
* プレイヤーに付与される効果（エフェクト・スコア補正など）を管理
********************************************************************************/
struct BuffData
{
	CEffect::enList effect; // 使用するエフェクト種類
	float time;             // 効果時間
	int addPoint;           // スコア倍率
	int missPoint;          // ミス時の倍率
	enType buff;            // バフ種類
};

class CBuff
{
public:
	//--------------------------------------
	// プレイヤーごとの効果状態
	//--------------------------------------
	struct PlayerImpact
	{
		std::vector<::EsHandle> ActiveEffects{}; // 再生中エフェクト
		CEffect::enList EffectType = CEffect::enList::Max;             // エフェクト種類
		float Time = 0.0f;                      // 効果残り時間
		float EffectTimer = 0.0f;               // 発生間隔タイマー
		int   Point = 1;                        // スコア倍率
		int   MissPoint = 1;                    // ミス倍率
	};

public:
	CBuff();
	~CBuff();

	//--------------------------------------
	// スコア計算
	// ID     : プレイヤーID
	// rhythm : リズム情報
	//--------------------------------------
	int CalculatePoint(int ID, int Point);

	// ミス時のポイント取得
	int MissPoint(int ID);

	// バフ適用
	// player     : 対象プレイヤー
	// attackType : 攻撃タイプ
	void AppBuff(
		int ID, int attackType);
	// 効果時間更新
	void Update(D3DXVECTOR3 pos);
	// 効果リセット
	void ImpactReset();
	//バフを生成
	bool GetBuff(enType buff) const;
	//全削除
	void AllReset();
private:
	// プレイヤーごとのバフ状態管理
	std::unordered_map<int, PlayerImpact>
		m_PlayerImpacts = {};
	// バフ設定テーブル（固定データ）
	static const BuffData s_BuffTable[];
private:
	enType      m_Buff;			//強化状態
	int			m_ID;			//プレイヤーのID取得
};