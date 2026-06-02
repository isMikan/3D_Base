#include "CCharacter.h"

CCharacter::CCharacter()
	: m_Speed	    ( 0.1f )
{
}

CCharacter::~CCharacter()
{
}

void CCharacter::Update()
{
	CSkinMeshObject::Update();
}

void CCharacter::Draw(const CCamera*pCamera)
{
	CSkinMeshObject::Draw(pCamera);
}
//アニメーションの更新
void CCharacter::Animation(
	int NextNo, double AnimSpeed)
{
	if (m_AnimNo != NextNo)
	{
		m_AnimNo = NextNo;
		m_AnimTime = AnimSpeed;

		m_pMesh->ChangeAnimSet(m_AnimNo, m_pAnimCtrl);
	}

	// 再生
	m_pAnimCtrl->SetTrackPosition(0, m_AnimTime);

	// 時間更新
	m_AnimTime += m_AnimSpeed;
}
