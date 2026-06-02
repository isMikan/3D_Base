#include "CRhythmManager.h"
#include "Asset/Effect/CEffect.h"
#include "CGameObject/CSpriteObject/CTIme/CTime.h"
#include "Scene/CGameData.h"
CRhythmManager::CRhythmManager()
	: m_pCSV	 (std::make_unique<CSV>())
	, m_Count    ( 0 )
	, m_LaneMap  ()
	, m_RhythmMap()
{	
}

CRhythmManager::~CRhythmManager()
{
	m_RhythmMap.clear();
	m_LaneMap.clear();
}

//動作関数
void CRhythmManager::Update()
{
	// m_RhythmMapは、音符タイプごとの音符のリストを持つマップ
	// pair.first で音符タイプ、pair.second が音符のベクター
	for (auto& pair : m_RhythmMap)
	{
		for (auto& rhythm : pair.second)
		{
			// 音符オブジェクトがnullptrの場合はスキップ
			if (!rhythm)
			{
				continue;
			}
			//リズムの動作関数
			rhythm->Update();
			// レーン管理
			LaneState(rhythm.get());
		}
	}
	//削除
	Delete();
}
//描画関数
void CRhythmManager::Draw(const CCamera* pCamera)
{
	for (auto& pair : m_RhythmMap)
	{
		for (auto& rhythm : pair.second)
		{
			if (rhythm != nullptr)
			{
				//リズムの描画
				rhythm->Draw(pCamera);
			}
		}
	}
}

//リズムの生成	
// CSVデータを読み込み、音符を生成する
void CRhythmManager::NewRhythm()
{
	// CSVから読み込んだノートデータの格納場所（リストまたは配列）
	CSV::ENEMY_DATA* pData = nullptr;
	//CSVのセル量
	int Sell = 0;
	//リズムデータ
	struct NoteData
	{
		enType type             = enType::None;				// 音符のタイプ
		double time             = 0.f;						// 出現時間
		CRhythm::enScale onkai  = CRhythm::enScale::Max;   // 音階
	};
	// 読み込んだデータをループして処理
	if (m_pCSV->LoadCSV(CGameData::GetCSV(), &pData, Sell))
	{
		// 実際に読み込んだ行数だけ処理
		for (int i = 0; i < Sell; ++i)
		{
			// ノートデータの取得
			CSV::ENEMY_DATA& n = pData[i];

			NoteData note;
			note.type  = static_cast<enType>(n.type);
			note.time  = n.time;
			note.onkai = static_cast<CRhythm::enScale>(n.onkai);
			//リズムの生成処理
			CreateRhythm(
				note.type, note.time, note.onkai);
		}
	}
	// CSVデータの削除（メモリ解放）
	m_pCSV->DeleteCSV();

}
//メッシュの接続
void CRhythmManager::LoadData(CRhythm* rhythm)
{
	//メッシュの接続
	rhythm->AttachMesh(*CMeshManager::GetStatic("Rhythm"));
}
//リズムの生成処理
void CRhythmManager::CreateRhythm(
	enType type, double AppTime, CRhythm::enScale scale)
{
	// リズムインスタンス生成
	auto rhythm = std::make_unique<CRhythm>();

	// レーン番号を取得（循環管理）
	int LaneNunber = LaneIndex();

	// 座標を計算して設定（X:レーン, Z:音階）
	rhythm->SetPosition(CalculatePosition(
		LaneNunber, rhythm->ScaleState(scale)));

	//メッシュの接続
	LoadData(rhythm.get());

	// レーン情報を設定
	CRhythm::enLane newLane
		= static_cast<CRhythm::enLane>(LaneNunber);
	//音階、レーン、出現時間を設定
	rhythm->SetOption(scale, newLane, AppTime);
	//リズムタイプを渡す
	rhythm->SetID((int)type);
	// マップに追加して生成
	m_RhythmMap[type].push_back(std::move(rhythm));
}
// レーン番号の循環管理
int CRhythmManager::LaneIndex()
{
	// レーンの最大数
	constexpr int Lane_Max = 9; 
	// 現在のカウントからレーン番号を算出
	int index = m_Count % Lane_Max;
	// 次回のためにカウントを更新
	//最大数を超えたら先頭に戻す
	m_Count = (m_Count + 1) % Lane_Max;

	return index;
}
//リズムの座標の計算
D3DXVECTOR3 CRhythmManager::CalculatePosition(
	int laneIndex, float scale)
{
// ・X方向はレーンごとに一定間隔で配置
// ・Y方向は固定
// ・Z方向は音階に応じて外部で計算した値を使用
	constexpr float Base_X        = -6.5f;  // X座標の基準位置
	constexpr float Lane_Interval = 1.7f;	// レーン間の間隔
	constexpr float Base_Y        = 2.0f;   // Y座標

	// レーンに応じたX座標を計算する
	float x = Base_X + laneIndex * Lane_Interval;
	//座標を返す
	return D3DXVECTOR3(x, Base_Y, scale);
}
//削除
void CRhythmManager::Delete()
{
	for (auto& pair : m_RhythmMap)
	{
		auto& rhythms = pair.second;

		rhythms.erase(
			std::remove_if(rhythms.begin(), rhythms.end(),
				[this](std::unique_ptr<CRhythm>& r)
				{
					if (r && r->GetState(CRhythm::Dead))
					{
						// LaneMap から削除
						for (auto it = m_LaneMap.begin(); it != m_LaneMap.end(); )
						{
							if (it->second == r.get())
							{
								it = m_LaneMap.erase(it);
							}
							else
							{
								++it;
							}
						}

						return true; 
					}
					return false;
				}),
			rhythms.end());
	}

}

// レーン管理
// 同一レーンに複数出現した場合、古い音符を削除する
void CRhythmManager::LaneState( CRhythm*rhythm )
{
	// 音符が出現してない場合はスキップ
	if (!rhythm->GetState(CRhythm::Live))
	{
		return;
	}
	// その音符のレーンを元に、既に出現済みの音符がm_LaneMapに登録されているか調べる
	auto it = m_LaneMap.find(rhythm->GetLane());
	// もし既に同じレーンに別の音符が存在し、
	// かつその音符が現在処理中の音符と異なる場合
	if (it != m_LaneMap.end() && it->second != rhythm)
	{			
		// 先に出現している古い音符を取得
		CRhythm* old = it->second;

		//古い音符が出現中の場合
		if (old && old->GetState(CRhythm::Live))
		{
			for (auto& p : m_RhythmMap)
			{
				auto& list = p.second;

				auto found = std::find_if(list.begin(), list.end(),
					[old](const std::unique_ptr<CRhythm>& ptr)
					{
						return ptr.get() == old;
					});
	
				if (found != list.end())
				{
					old->SetState(CRhythm::Delete);				//削除
					break;
				}
			}
		}
		// 音符自体を各リストから削除
		// m_LaneMapに新しい音符を登録する
		m_LaneMap[rhythm->GetLane()] = rhythm;
	}
	else
	{
		// 同じレーンに音符がまだ登録されていなければ、現在の音符を登録する
		m_LaneMap[rhythm->GetLane()] = rhythm;
	}
}