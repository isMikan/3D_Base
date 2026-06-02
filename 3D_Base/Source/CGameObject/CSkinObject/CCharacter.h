#pragma once
#include "CGameObject/CSkinObject/CSkinMeshObject.h"
/**************************************************
*   キャラクタークラス
**/
class CCharacter
	: public CSkinMeshObject
{
public:
	CCharacter();
	virtual ~CCharacter();

	virtual void Update() override;
	virtual void Draw(const CCamera* pCamera) override;
protected:
	//アニメーションの更新
	void Animation(
		int NextNo, double AnimSpeed = 0.f);
protected:
	float	m_Speed;	//移動速度
};