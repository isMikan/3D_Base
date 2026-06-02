#pragma once
#include "Asset/SoundManager/CSoundManager.h"
/********************************************************************************
*	コンボクラス
**/
class Combo 
{
public:
    // コンボを増加
    void AddCombo();
    // ミスを増加
    void AddMiss();

    // 初期化
    void Reset();
    int  Bonus();
    // ボーナスを取得
    int GetBonus() const { return m_Bonus; }
    // コンボ数を取得
    int GetCombo() const { return m_Combo; }
    // ミスを取得
    int GetMiss() const { return m_Miss; }
    // 最大コンボ数を取得
    int GetMaxCombo() const { return m_MaxCombo; }
private:
    int m_Combo    = 0;    // 現在のコンボ数
    int m_Miss     = 0;    // 現在のコンボ数
    int m_MaxCombo = 0;    // 最大コンボ数
    int m_Bonus    = 1;    // ボーナス数
};
