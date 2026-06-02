#include "CRhythmData.h"
//音符のタイプごとに色、SE、エフェクトを指定
const std::vector<RhythmData> s_RhythmTable =
{
	  //Aタイプ
	 RhythmData(D3DXVECTOR4(0,1,0,1), CSoundManager::enList::SE_C_Low,
	  CEffect::enList::AppA, CEffect::enList::DeleteA),
	  //Bタイプ
     RhythmData(D3DXVECTOR4(1,0,0,1), CSoundManager::enList::SE_C,
     CEffect::enList::AppB, CEffect::enList::DeleteB),
     //Xタイプ
     RhythmData(D3DXVECTOR4(0,0,1,1), CSoundManager::enList::SE_C,
     CEffect::enList::AppX, CEffect::enList::DeleteX),
     //Yタイプ
     RhythmData(D3DXVECTOR4(1,1,0,1), CSoundManager::enList::SE_C_High,
     CEffect::enList::AppY, CEffect::enList::DeleteY)
};