#pragma once
#include "DxLib.h"
#include "../Camera/Camera.h"
#include "../Note/NoteManager.h"
#include "../Input/InputManager.h"
#include "../Judge/JudgeManager.h"
#include "../Sound/Sound.h"
#include "../Player/Player.h"
#include "../Enemy/Enemy.h"
#include "../Bullet/BulletManager.h"
#include "../Pause/Pause.h"
#include "../Sougen/Sougen.h"
#include "../HitEffect/NoteHitEffect.h"

class GameScene
{
public:

    GameScene();
    ~GameScene();

    void Init(int difficulty);

    void Update();

    void Draw();

    void End();

    bool IsGameClear() const;

    bool IsGameOver() const;

    bool IsBranchRequested() const;

    // 分岐選択が完了したか
    bool IsBranchDecided() const;

    // 選択した分岐先
    int GetSelectedBranch() const;

    // ポーズ結果
    bool IsRetry() const;
    bool IsReturnTitle() const;

private:

    Camera m_Camera;

    NoteManager m_NoteManager;

    InputManager m_Input;

    JudgeManager m_Judge;

    Sound m_Sound;

    Player m_Player;

    Enemy m_Enemy;

    BulletManager m_BulletManager;

    NoteHitEffect m_NoteHitEffect;

    int m_StartTime;

    float m_CurrentTime;

    float m_AutoMoveTime;

    int m_Difficulty;

    // スコア・コンボ
    int m_Score;
    int m_Combo;
    int m_MaxCombo;

    JudgeType m_LastJudge = NONE;

    Pause m_Pause;

    bool m_IsRetry;
    bool m_IsReturnTitle;
    bool m_BGMStarted;
    bool m_IsBranchRequested;

    // ゲーム開始前の待機
    bool m_IsWaitingStart;
    int m_WaitStartTime;

    // 分岐画面
    bool m_IsBranchSelecting;

    // 分岐ルート
    int m_SelectedBranch;

    // 分岐後の再開カウントダウン
    bool m_IsBranchCountdown;
    int m_BranchCountdownStart;

    // 分岐画面に入った時刻
    int m_BranchPauseStart;

    // 敵の再出現管理
    bool m_IsEnemyRespawning;
    int m_EnemyRespawnTime;

    // 分岐決定フラグ
    bool m_IsBranchDecided;

    // ステージ
    int m_StageHandle;

    // 草原ステージを使用しているか
    bool m_UseGrassland;
};