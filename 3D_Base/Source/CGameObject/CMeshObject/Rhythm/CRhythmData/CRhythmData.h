#pragma once
#include "Asset/Effect/CEffect.h"
#include "Asset/SoundManager/CSoundManager.h"
#include <d3dx9math.h>
//タイプごとの設定
struct RhythmData
{
	D3DXVECTOR4           Color;	    //色
	CSoundManager::enList SE;	        //SE
	CEffect::enList       AppEffect;	//出現エフェクト
	CEffect::enList       DeleteEffect;	//削除エフェクト

	RhythmData(
		D3DXVECTOR4 color,		
		CSoundManager::enList se,
		CEffect::enList App,
		CEffect::enList Delete)
		: Color       ( color )
		, SE          ( se )
		, AppEffect   ( App )
		, DeleteEffect( Delete )
	{
	}
};
//リズムテーブル
extern const std::vector<RhythmData> s_RhythmTable;
