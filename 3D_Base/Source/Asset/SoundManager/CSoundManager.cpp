#include "CSoundManager.h"
#include "MyMacro.h"

CSoundManager::CSoundManager()
	: m_pSound	()
{
	//インスタンス生成.
	for( int i = 0; i < enList::max; i++ )
	{
		m_pSound[i] = new CSound();
	}
}

CSoundManager::~CSoundManager()
{
	Release();

	//インスタンス破棄.
	for( int i = enList::max - 1; i >= 0; i-- )
	{
		SAFE_DELETE( m_pSound[i] );
	}
}

//サウンドデータ読込関数.
bool CSoundManager::Load( HWND hWnd )
{
	struct SoundList
	{
		int listNo;				//enList列挙型を設定.
		const TCHAR path[256];	//ファイルの名前(パス付き).
		const TCHAR alias[32];	//エイリアス名.
	};
	SoundList SList[] =
	{
		{ enList::BGM1,			_T("BGM\\BGM1.mp3"),   _T("BGM1")	},
		{ enList::BGM2,			_T("BGM\\BGM2.mp3"),   _T("BGM2")	},
		{ enList::BGM3,			_T("BGM\\BGM3.mp3"),   _T("BGM3")	},

		{ enList::Title ,		_T("BGM\\Title.mp3"),  _T("Title")	},
		{ enList::Select,		_T("BGM\\Select.mp3"), _T("Select")	},
		{ enList::Result,		_T("BGM\\Result.mp3"), _T("Result")	},

		{ enList::SE_AttackBY,	_T("SE\\AttackB.mp3"), _T("SE_AttackBY")},
		{ enList::SE_AttackAX,	_T("SE\\AttackX.mp3"), _T("SE_AttackAX")},
		{ enList::SE_Hit,	    _T("SE\\AttackY.mp3"), _T("SE_Hit")},
		{ enList::SE_Buff,	    _T("SE\\AttackA.mp3"), _T("SE_Buff")},
		
		//音符（Nomal）
		{ enList::SE_C,			_T("SE\\Piano\\Nomal\\SE_Do.mp3"),		_T("SE_C")	},
		{ enList::SE_CS,		_T("SE\\Piano\\Nomal\\SE_Do#.mp3"),		_T("SE_CS")	},
		{ enList::SE_D,			_T("SE\\Piano\\Nomal\\SE_Re.mp3"),		_T("SE_D")	},
		{ enList::SE_DS,		_T("SE\\Piano\\Nomal\\SE_Re#.mp3"),		_T("SE_DS")	},
		{ enList::SE_E,			_T("SE\\Piano\\Nomal\\SE_Mi.mp3"),		_T("SE_E")	},
		{ enList::SE_F,			_T("SE\\Piano\\Nomal\\SE_Fa.mp3"),		_T("SE_F")	},
		{ enList::SE_FS,		_T("SE\\Piano\\Nomal\\SE_Fa#.mp3"),		_T("SE_FS")	},
		{ enList::SE_G,			_T("SE\\Piano\\Nomal\\SE_So.mp3"),		_T("SE_G")	},
		{ enList::SE_GS,		_T("SE\\Piano\\Nomal\\SE_So#.mp3"),		_T("SE_GS")	},
		{ enList::SE_A,			_T("SE\\Piano\\Nomal\\SE_Ra.mp3"),		_T("SE_A")	},
		{ enList::SE_AS,		_T("SE\\Piano\\Nomal\\SE_Ra#.mp3"),		_T("SE_AS")	},
		{ enList::SE_B,			_T("SE\\Piano\\Nomal\\SE_Si.mp3"),		_T("SE_B")	},

		//音符（Low）
		{ enList::SE_C_Low,   _T("SE\\Piano\\Low\\SE_Do_Low.mp3"),     _T("SE_C_Low") },
		{ enList::SE_CS_Low,  _T("SE\\Piano\\Low\\SE_Do#_Low.mp3"),    _T("SE_CS_Low") },
		{ enList::SE_D_Low,   _T("SE\\Piano\\Low\\SE_Re_Low.mp3"),     _T("SE_D_Low") },
		{ enList::SE_DS_Low,  _T("SE\\Piano\\Low\\SE_Re#_Low.mp3"),    _T("SE_DS_Low") },
		{ enList::SE_E_Low,   _T("SE\\Piano\\Low\\SE_Mi_Low.mp3"),     _T("SE_E_Low") },
		{ enList::SE_F_Low,   _T("SE\\Piano\\Low\\SE_Fa_Low.mp3"),     _T("SE_F_Low") },
		{ enList::SE_FS_Low,  _T("SE\\Piano\\Low\\SE_Fa#_Low.mp3"),    _T("SE_FS_Low") },
		{ enList::SE_G_Low,   _T("SE\\Piano\\Low\\SE_So_Low.mp3"),     _T("SE_G_Low") },
		{ enList::SE_GS_Low,  _T("SE\\Piano\\Low\\SE_So#_Low.mp3"),    _T("SE_GS_Low") },
		{ enList::SE_A_Low,   _T("SE\\Piano\\Low\\SE_Ra_Low.mp3"),     _T("SE_A_Low") },
		{ enList::SE_AS_Low,  _T("SE\\Piano\\Low\\SE_Ra#_Low.mp3"),    _T("SE_AS_Low") },
		{ enList::SE_B_Low,   _T("SE\\Piano\\Low\\SE_Si_Low.mp3"),     _T("SE_B_Low") },

		//音符(High)
		{ enList::SE_C_High,   _T("SE\\Piano\\High\\SE_Do_high.mp3"),     _T("SE_C_High") },
		{ enList::SE_CS_High,  _T("SE\\Piano\\High\\SE_Do#_High.mp3"),    _T("SE_CS_High") },
		{ enList::SE_D_High,   _T("SE\\Piano\\High\\SE_Re_High.mp3"),     _T("SE_D_High") },
		{ enList::SE_DS_High,  _T("SE\\Piano\\High\\SE_Re#_High.mp3"),    _T("SE_DS_High") },
		{ enList::SE_E_High,   _T("SE\\Piano\\High\\SE_Mi_High.mp3"),     _T("SE_E_High") },
		{ enList::SE_F_High,   _T("SE\\Piano\\High\\SE_Fa_High.mp3"),     _T("SE_F_High") },
		{ enList::SE_FS_High,  _T("SE\\Piano\\High\\SE_Fa#_High.mp3"),    _T("SE_FS_High") },
		{ enList::SE_G_High,   _T("SE\\Piano\\High\\SE_So_High.mp3"),     _T("SE_G_High") },
		{ enList::SE_GS_High,  _T("SE\\Piano\\High\\SE_So#_High.mp3"),    _T("SE_GS_High") },
		{ enList::SE_A_High,   _T("SE\\Piano\\High\\SE_Ra_High.mp3"),     _T("SE_A_High") },
		{ enList::SE_AS_High,  _T("SE\\Piano\\High\\SE_Ra#_High.mp3"),    _T("SE_AS_High") },
		{ enList::SE_B_High,   _T("SE\\Piano\\High\\SE_Si_High.mp3"),     _T("SE_B_High") },

		{ enList::SE1,		   _T("SE\\Bonus.mp3"),					   _T("SE1") },//まだダウンロードしてない
		{ enList::SE2,		   _T("SE\\rhythm2.mp3"),					   _T("SE2") },//まだダウンロードしてない
	};
	//配列の最大要素数を算出 (配列全体のサイズ/配列1つ分のサイズ).
	int list_max = sizeof( SList ) / sizeof( SList[0] );
	for( int i = 0; i < list_max; i++ )
	{
		if( m_pSound[SList[i].listNo]->Open(
			SList[i].path,
			SList[i].alias,
			hWnd ) == false )
		{
			return false;
		}
	}

	return true;
}

//サウンドデータ解放関数.
void CSoundManager::Release()
{
	//開いた時と逆順で閉じる.
	for( int i = enList::max - 1; i >= 0; i-- )
	{
		if( m_pSound[i] != nullptr )
		{
			m_pSound[i]->Close();
		}
	}
}
