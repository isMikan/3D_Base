#pragma once
#include "CGameObject/CMeshObject/CStaticMeshObject.h"
#include "Asset/Effect/CEffect.h"
/********************************************************************************
* リズムクラス
**/
class CRhythm
	: public CStaticMeshObject,public CollisionListener
{
public:
	//リズムの音階（Y座標の設定）
	enum enScale
	{
		C = 0,		// ド
		Cs,		// ド＃
		D,		// レ  
		Ds,		// レ＃
		E,		// ミ
		F,		// ファ
		Fs,		// ファ＃
		G,		// ソ
		Gs,		// ソ＃
		A,		// ラ
		As,		// ラ＃
		B,		// シ
		Max     // 
	};

	//リズムの配置（X座標の設定）
	enum enLane
	{
		H = 0,		
		I,J,K,L,
		M,N,O,P,Q,
		None = -1,
	};

	//リズムの状態
	enum enState
	{
		App    = 1 << 0,  //出現前
		Live   = 1 << 1,  //出現中 
		Delete = 1 << 2,  //削除中
		Dead   = 1 << 3,  //削除済
	};
public:
	//コンストラクタ
	CRhythm();
	//デストラクタ
	~CRhythm()override;
	//動作関数
	virtual void Update() override;
	//描画関数
	virtual void Draw(
		const CCamera* pCamera) override;
public:
	//状態を取得
	bool GetState(enState state) const;
	//状態を設定
	void SetState(enState state) { m_State = state; };
    //レーンを取得
	enLane GetLane()const { return m_Lane; }
	//音階設定と時間設定
	void SetOption(
		int pScale, enLane pLane, double pTime);
	//リズムタイプ取得
	void SetID(int ID) { m_ID = ID; }
	//リズムタイプ
	int  GetID()const { return m_ID; }
	//リズムを破壊したときの得点
	int Point() const;
	//音階の座標の計算
	float ScaleState(int scale);
	//エフェクト出現
	void Effect(
		CEffect::enList Type, float scale);
protected:
	//当たり判定
	void OnCollision(CollisionBase* pCollider)override {};
private:
	enLane  m_Lane;			//リズムの配置
	enState m_State;		//リズムの状態
	int     m_Scale;        //音階
	int		m_ID;			//リズムタイプ
	bool    m_ActSE;		//SE
private:
	double      m_AppTime;       //リズムの出現時間
	double      m_LiveTime;      //出現してからの時間
};
