#pragma once
#include "CSound.h"		//サウンドクラス.
#include "Singleton.h"
/**************************************************
*	サウンドマネージャークラス.
*	Manager(マネージャー)：管理者.
*		Singleton(シングルトン：デザインパターンの１つ)で作成.
**/
class CSoundManager
	:public Singleton<CSoundManager>
{
public:
	//サウンドリスト列挙型.
	enum enList
	{
		//BGM
		BGM1,	//ローファイ少女は今日も寝不足
		BGM2,	//シャイニングスター
		BGM3,	//スーパースター

		Title,
		Select,
		Result,

		//プレイヤー
		SE_AttackAX,	//アタックA,X
		SE_AttackBY,	//アタックB,Y

		SE_Hit,			//攻撃が当たった
		SE_Buff,		//バフ
		//音符(ノーマル)
		SE_C,	//ド
		SE_CS,	//ド
		SE_D,	//レ
		SE_DS,	//レ
		SE_E,	//ミ
		SE_F,	//ファ
		SE_FS,	//ファ
		SE_G,	//ソ
		SE_GS,	//ソ
		SE_A,	//ラ
		SE_AS,	//ラ
		SE_B,	//シ

		//音符(Low）
		SE_C_Low ,	//ド
		SE_CS_Low,	//ド
		SE_D_Low ,	//レ
		SE_DS_Low,	//レ
		SE_E_Low ,	//ミ
		SE_F_Low ,	//ファ
		SE_FS_Low,	//ファ
		SE_G_Low ,	//ソ
		SE_GS_Low,	//ソ
		SE_A_Low ,	//ラ
		SE_AS_Low,	//ラ
		SE_B_Low ,	//シ


		//音符(high）
		SE_C_High,	//ド
		SE_CS_High,	//ド
		SE_D_High,	//レ
		SE_DS_High,	//レ
		SE_E_High,	//ミ
		SE_F_High,	//ファ
		SE_FS_High,	//ファ
		SE_G_High,	//ソ
		SE_GS_High,	//ソ
		SE_A_High,	//ラ
		SE_AS_High,	//ラ
		SE_B_High,	//シ

		SE1,
		SE2,

		//音が増えたら「ここ」に追加してください.
		max,		//最大数.
	};

private:
	friend class Singleton<CSoundManager>;
	CSoundManager();
public:
	~CSoundManager();

	//サウンドデータ読込関数.
	bool Load( HWND hWnd );
	//サウンドデータ解放関数.
	void Release();

	//SEを再生する.
	static void PlaySE( enList list ) {
		CSoundManager::GetInstance()->m_pSound[list]->PlaySE();
	}

	//ループ再生する.
	static void PlayLoop( enList list ) {
		CSoundManager::GetInstance()->m_pSound[list]->PlayLoop();
	}
	//停止する.
	static void Stop( enList list ) {
		CSoundManager::GetInstance()->m_pSound[list]->Stop();
	}
	static void PlayFrom(enList list, DWORD startMs, bool bNotify = false) {
		CSoundManager::GetInstance()->m_pSound[list]->PlayFrom(startMs, bNotify);
	}

	static void SetVolume(enList list, LONG volume)
	{
		CSoundManager::GetInstance()->m_pSound[list]->SetVolume(volume);
	}
private:
	CSound*		m_pSound[enList::max];
};