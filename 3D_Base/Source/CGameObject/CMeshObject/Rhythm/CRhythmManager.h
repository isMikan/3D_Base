#pragma once
#include "Global.h"
#include "CRhythm.h"
#include "CSV/CSV.h"				//CSVクラス
#include <map>
#include <vector>
/********************************************************************************
* リズムマネージャークラス
**/
class CRhythmManager
{
public:
	//コンストラクタ
	CRhythmManager();
	//デストラクタ
	~CRhythmManager();
	//動作関数
	virtual void Update();
	//描画関数
	virtual void Draw(const CCamera* pCamera);
	//リズムの生成
	// CSVデータを読み込み、音符を生成する
	void NewRhythm();
	//リズムの管理マップ取得
	const std::map<enType, std::vector<std::unique_ptr<CRhythm>>>&
		GetRhythmGroups() const
	{
		return m_RhythmMap;
	}
protected:
	//メッシュの接続
	void LoadData(CRhythm* rhythm);
	//リズムの生成処理
	void CreateRhythm(
		enType type, double AppTime, CRhythm::enScale scale);
protected:
	// レーン番号の循環管理
	int LaneIndex();
	//リズムの座標の計算
	D3DXVECTOR3 CalculatePosition(
		int laneIndex, float scale);
protected:
	//削除
	void Delete();
	// レーン管理
	// 同一レーンに複数出現した場合、古い音符を削除する
	void LaneState(CRhythm* rhythm);
private:
	//CSVクラス
	std::unique_ptr<CSV> m_pCSV;
private:
	//リズムの管理マップ
	std::map<enType, std::vector<std::unique_ptr<CRhythm>>> m_RhythmMap;
	//レーンの管理マップ
	std::map<CRhythm::enLane, CRhythm*>     m_LaneMap;
	// レーン割り当て用カウンタ
	int m_Count;
};
