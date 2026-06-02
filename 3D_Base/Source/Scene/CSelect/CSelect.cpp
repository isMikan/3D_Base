#include "CSelect.h"

// 定数定義
namespace
{
	static const D3DXVECTOR3 Back_Pos  
		= D3DXVECTOR3(-0.1f, 1.5f, 20.f);	//背景座標
	static const D3DXVECTOR3 Logo_Pos  
		= D3DXVECTOR3(350.f, 50.f, 0.f);	//ロゴ座標
	static const D3DXVECTOR3 Mode_Pos  
		= D3DXVECTOR3(1050.f, 0.f, 0.f);	//モード座標
	static const D3DXVECTOR3 Name_Pos   
		= D3DXVECTOR3(390.f, 600.f, 0.f);	//レコードネーム座標
	static const D3DXVECTOR3 Camera_Pos
		= D3DXVECTOR3(0.0f, 1.0f, -2.0f);	//カメラ座標
	static const D3DXVECTOR3 Look_Pos   
		= D3DXVECTOR3(0.0f, 1.0f, 10.0f);	//カメラの方向座標
	static const D3DXVECTOR3 Light_Pos  
		= D3DXVECTOR3( 1.f, 1.f, -1.f );	//ライト座標
	//レコードの数
	constexpr int RecordCount = 4;    
	// 回転速度
	static constexpr float m_RotSpeed  = 0.02f; 
	// レコード間隔
	static constexpr float m_Space     = 650.f; 
	// 補間速度
	static constexpr float m_LerpSpeed = 0.2f;  
	// Y座標固定値
	static constexpr float m_PosY      = 350.f;   

	//レコード画像を複数取得
	std::vector<std::string> Records =
	{
		"Record01",
		"Record02",
		"Record03",
		"Record04",
	};

	//レコードの画像サイズ
	static constexpr float Record_Scale = 2.f;
}
//コンストラクタ.
CSelect::CSelect()
	: CScene			(  )
	, m_PosX			( 0.f )
	, m_RecordRot		( 0.f )
{
}
//デストラクタ.
CSelect::~CSelect()
{
	//破棄関数
	Release();
}
//構成関数
void CSelect::Create()
{
	////スプライトのインスタンス作成.
	m_pBack   = std::make_unique<CSpriteObject>();
	m_pMode   = std::make_unique<CUIObject>();
	m_pLogo   = std::make_unique<CUIObject>();
	m_pName   = std::make_unique<CUIObject>();

	for (int i = 0; i < RecordCount; ++i)  // レコード数
	{
		auto record = std::make_unique<CUIObject>();
		m_pRecords.push_back(std::move(record));
	}
}
//ロード関数
HRESULT CSelect::LoadData()
{

	//背景の画像の読み込み、座標の設定
	m_pBack->AttachSprite(
		*CSpriteManager::GetSprite3D("SelectBack"));
	m_pBack->SetPosition(Back_Pos);
	//シーンロゴの画像の読み込み、パターン番号の設定、座標の設定
	m_pLogo->AttachSprite(
		*CSpriteManager::GetSprite2D("Logo"));
	m_pLogo->SetPatternNo(0, 2);
	m_pLogo->SetPosition(Logo_Pos);
	//モードの画像の読み込み、座標の設定
	m_pMode->AttachSprite(
		*CSpriteManager::GetSprite2D("ModeText"));
	m_pMode->SetPosition(Mode_Pos);
	//レコードネームの画像の読み込み、座標の設定
	m_pName->AttachSprite(
		*CSpriteManager::GetSprite2D("StageName"));
	m_pName->SetPosition(Name_Pos);

	for (size_t i = 0; i < m_pRecords.size(); ++i)
	{
		//レコードの座標
		const D3DXVECTOR3 Record_Pos
			= D3DXVECTOR3(394.f + i * 650.f, 94.f, 0.f);
		//レコードの画像の読み込み、パターン番号の設定、座標の設定、サイズ設定
		m_pRecords[i]->AttachSprite(*CSpriteManager::GetSprite2D(Records[i]));

		m_pRecords[i]->SetPosition(Record_Pos);
		m_pRecords[i]->SetScale(Record_Scale);
	}

	// カメラの座標や角度の設定
	CCamera::GetInstance()->SetCamera(Camera_Pos, Look_Pos);
	//ライトの設定
	CCamera::GetInstance()->SetLight(Light_Pos);

	return S_OK;
}
//破棄関数
void CSelect::Release()
{
}
//動作関数
void CSelect::Update()
{
	//BGMをループ再生する
	CSoundManager::PlayLoop(CSoundManager::enList::Select);
	//レコードのサイズを取得
	const int num = (int)m_pRecords.size();
	//レコードの動作関数
	Record();
	//選択肢の設定
	Selecter(m_Select, num, m_Start, true);

	//--------------------
	// シーン遷移
	//--------------------
	//選択中の場合
	if (m_Start == false)
	{
		//選択肢が０じゃない場合
		if (m_Select > 0)
		{
			//レコードネームのパターン番号を設定
			m_pName->SetPatternNo(0, m_Select - 1);
		}
		//プレイヤーの人数選択
		//PlayerSelect();
	}
	else	//決定
	{
		//フェードを進行
		if (CFade::GetInstance()->FadeOut())
		{
			//音楽を停止
			CSoundManager::Stop(CSoundManager::enList::Select);

			// 選択内容に応じて遷移先を分岐
			switch (m_Select)
			{
			case 0:
				//タイトルシーンに遷移
				SceneManager::GetInstance()->NextScene(SceneManager::Title);
				break;
			case 1:
			case 2:
			case 3:
				//モードを選択
				CGameData::GetInstance()->SetMode(m_Select - 1);
				//ゲームシーンに遷移
				SceneManager::GetInstance()->NextScene(SceneManager::Game);
				break;
			}
			//選択可能
			m_Start = false;
		}
	}


}
//描画関数
void CSelect::Draw()
{
	// カメラのインスタンスを取得
	auto* camera = CCamera::GetInstance();

	camera->Camera();		//カメラ関数
	camera->Projection();	//プロジェクション関数

	CDirectX11::GetInstance()->SetDepth(false);

	m_pBack->Draw(camera);

	for (auto& record : m_pRecords)
	{
		record->Draw();
	}
	m_pLogo->Draw();
	m_pMode->Draw();

	// タイトル以外のシーンではステージ名を描画
	if (m_Select != 0) 
	{
		m_pName->Draw();
	}
	//フェードの描画
	CFade::GetInstance()->Draw(camera);

	CDirectX11::GetInstance()->SetDepth(true);

}
//レコードの動作関数
void CSelect::Record()
{
	// レコードの回転
	m_RecordRot -= m_RotSpeed;

	for (auto& record : m_pRecords)
	{
		//レコードのZ座標を設定
		record->SetRotation(0.f, 0.f, m_RecordRot);
	}

	//--------------------
	// レコードの移動
	//--------------------
	// 650pxずつ移動
	float m_Scroll = -(m_Select * m_Space); 
	//スクロール移動の速度
	m_PosX += (m_Scroll - m_PosX) * m_LerpSpeed;

	//--------------------
	// レコードの配置
	//--------------------
	for (size_t i = 0; i < m_pRecords.size(); ++i)
	{
		// 各レコードの座標の間隔を設定
		float m_RecordPosX = m_Space + i * m_Space + m_PosX;
		//座標を設定
		m_pRecords[i]->SetPosition(m_RecordPosX, m_PosY, 0.f);
	}
}
 //プレイヤーの人数選択
void CSelect::PlayerSelect()
{
	// 最大プレイヤー数
	static constexpr int Max_Player = 2;  
	// 操作対象となるプレイヤー番号（0番コントローラ）
	static constexpr int Player_Index = 0;
	// XInputのシングルトンからプレイヤーのゲームパッドを取得
	CXInput* pPad = CXInput::GetInstance(Player_Index);

	//接続したコントローラーの数
	int m_PadCount = 0;

	// コントローラーの接続をチェック
	for (int i = 0; i < Max_Player; i++) 
	{
		if (pPad->IsControllerConnected(i))
		{
			m_PadCount++;
		}
	}
	// UIやパターン番号に反映
	m_pMode->SetPatternNo(0, m_PadCount);
	 //プレイヤー人数を決定
	CGameData::GetInstance()->SetPlayNo(m_PadCount);
}
