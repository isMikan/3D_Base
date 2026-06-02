#include "CGameObject.h"

//コンストラクタ.
CGameObject::CGameObject()
	: m_vPosition	()
	, m_vRotation	()
	, m_vScale		( 1.0f, 1.0f, 1.0f )
{
    D3DXMatrixIdentity(&m_WorldTrans);
}

//デストラクタ.
CGameObject::~CGameObject()
{
}

const D3DXMATRIX& CGameObject::GetWorldMatrix() const
{
        //スケール行列、回転行列、平行移動行列.
        D3DXMATRIX scale, rot, pos;
        //拡大縮小行列作成.
        D3DXMatrixScaling(
            &scale, m_vScale.x, m_vScale.y, m_vScale.z);
        //回転する行列を作る
        D3DXMatrixRotationYawPitchRoll(
            &rot,
            m_vRotation.y,
            m_vRotation.x,
            m_vRotation.z
        );
        //平行移動行列作成.
        D3DXMatrixTranslation(
            &pos, m_vPosition.x, m_vPosition.y, m_vPosition.z);

        m_WorldTrans = scale * rot * pos;

    return m_WorldTrans;
}
