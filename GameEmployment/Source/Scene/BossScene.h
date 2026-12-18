#pragma once
#include "DxLib.h"
#include "../Camera/Camera.h"
#include "../Utyuu/Utyuu.h"
#include "../Note/NoteManager.h"
#include "../Input/InputManager.h"
#include "../Judge/JudgeManager.h"
#include "../Player/Player.h"
#include "../HitEffect/NoteHitEffect.h"
#include "../Rasubosu/Rasubosu.h"
#include "../Bullet/BulletManager.h"
#include "../Sound/Sound.h"
#include "../Sound/SE.h"

class BossScene
{
public:

    BossScene();

    void Init();
    void Update();
    void Draw();
    void End();

    bool IsGameClear() const;
    bool IsGameOver() const;

private:

    // カメラ・背景
    Camera m_Camera;
    Utyuu m_Utyuu;

    // ノーツ関連
    NoteManager m_NoteManager;
    InputManager m_Input;
    JudgeManager m_Judge;

    // ラスボス
    Rasubosu m_Rasubosu;

    // プレイヤー
    Player m_Player;

    BulletManager m_BulletManager;

    // ノーツヒットエフェクト
    NoteHitEffect m_NoteHitEffect;

    // 時間管理
    int m_StartTime;
    float m_CurrentTime;

    // ゲーム開始待機
    bool m_IsWaitingStart;
    int m_WaitStartTime;

    // スコア・コンボ
    int m_Score;
    int m_Combo;
    int m_MaxCombo;

    JudgeType m_LastJudge;

    // サウンド
    Sound m_Sound;
    SE m_SE;
};