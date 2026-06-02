#include "CCombo.h"
#include <algorithm>
//コンボを増やす
void Combo::AddCombo()
{
        //コンボを加算
        m_Combo = std::clamp(m_Combo + 1, 0, 99);
        // 5コンボごとにSE
        if ( m_Combo % 5 == 0)
        {

            CSoundManager::PlaySE(CSoundManager::enList::SE1);

        }

        //コンボが最大コンボを上回った場合
        if (m_Combo > m_MaxCombo)
        {
            // 最大コンボの更新
            m_MaxCombo = m_Combo;
        }
}
//ミスを増加
void Combo::AddMiss()
{
    //ミスを増やす
    m_Miss = std::clamp(m_Miss + 1, 0, 9999);
}
//初期化
void Combo::Reset()
{
    m_Combo = 0;
}

int Combo::Bonus()
{
    return 1 + m_Combo / 5;
}
