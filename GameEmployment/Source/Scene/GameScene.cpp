#include "GameScene.h"
#include "../Judge/JudgeManager.h"
#include "../Sound/Sound.h"
#include "../Sound/SE.h"
#include "../Player/Player.h"
#include "../Enemy/Enemy.h"
#include "../Skybox/Skybox.h"
#include "../Pause/Pause.h"
#include "../Sougen/Sougen.h"
#include "../Utyuu/Utyuu.h"
#include "../HitEffect/NoteHitEffect.h"

SE m_SE;

Skybox m_Skybox;

Sougen m_Sougen;

Utyuu m_Utyuu;

GameScene::GameScene()
{
    m_StartTime = 0;
    m_CurrentTime = 0.0f;
    m_AutoMoveTime = 0.0f;

    m_IsRetry = false;
    m_IsReturnTitle = false;
    m_BGMStarted = false;
    m_IsBranchRequested = false;

    m_IsWaitingStart = true;
    m_WaitStartTime = 0;

    m_Difficulty = 1;

    m_IsBranchSelecting = false;
    m_SelectedBranch = 0;

    m_IsBranchDecided = false;

    m_IsEnemyRespawning = false;
    m_EnemyRespawnTime = 0;
}

GameScene::~GameScene()
{

}

void GameScene::Init(int difficulty)
{
    m_Difficulty = difficulty;

    m_IsRetry = false;
    m_IsReturnTitle = false;

    // ポーズ初期化
    m_Pause.Init();

    m_LastJudge = NONE;

    // カメラ
    m_Camera.Init();


    // ステージ読み込み
    if (m_Difficulty == 0)
    {
        // EASY：以前のSkybox
        m_Skybox.Init("Data/Skybox/Skybox.x");
    }
    else if (m_Difficulty == 1)
    {
        // NORMAL：夜空
        m_Skybox.Init("Data/Skybox/Night.x");
    }
    else if (m_Difficulty == 2)
    {
        // HARD：火山
        m_Skybox.Init("Data/Skybox/Kazan.x",20.0f);
    }

    // プレイヤー
    m_Player.Init();

    // 敵
    m_Enemy.Init(m_Difficulty);

    m_IsEnemyRespawning = false;
    m_EnemyRespawnTime = 0;

    // ノーツ
    const char* scorePath = "Data/Score/test.txt";

    if (m_Difficulty == 0)
    {
        scorePath = "Data/Score/test_easy.txt";
    }
    else if (m_Difficulty == 2)
    {
        scorePath = "Data/Score/test_hard.txt";
    }

    m_NoteManager.Init(scorePath);

    m_BulletManager.Init();

    m_Sound.Init();
    m_SE.Init();

    // BGMはまだ再生しない
    m_BGMStarted = false;

    // 3秒間の開始待ち
    m_IsWaitingStart = true;
    m_WaitStartTime = GetNowCount();

    // ゲーム時間はまだ進めない
    m_StartTime = 0;
    m_CurrentTime = 0.0f;
    m_AutoMoveTime = 0.0f;

    m_CurrentTime = 0.0f;
    m_AutoMoveTime = 0.0f;

    m_IsBranchRequested = false;
    m_IsBranchSelecting = false;
    m_SelectedBranch = 0;

    m_IsBranchCountdown = false;
    m_BranchCountdownStart = 0;
    m_BranchPauseStart = 0;
    m_IsBranchDecided = false;

    // スコア・コンボ初期化
    m_Score = 0;
    m_Combo = 0;
    m_MaxCombo = 0;
}

void GameScene::Update()
{
    m_Input.Update();

    // 分岐画面に入る
    if (m_IsBranchRequested && !m_IsBranchSelecting)
    {
        m_IsBranchSelecting = true;

        // 分岐要求をリセット
        m_IsBranchRequested = false;

        m_SelectedBranch = 0;

        // 停止時刻を記録
        m_BranchPauseStart = GetNowCount();

        // BGM停止
        m_Sound.StopBGM();
    }

    // 分岐選択中
    if (m_IsBranchSelecting)
    {
        // 難易度によって選択肢の数を変更
        int branchCount = 2;

        if (m_Difficulty == 0)
        {
            branchCount = 4;
        }
        else if (m_Difficulty == 1)
        {
            branchCount = 3;
        }

        // 左キー：前の選択肢
        if (m_Input.IsLeftTrigger())
        {
            m_SelectedBranch--;

            if (m_SelectedBranch < 0)
            {
                m_SelectedBranch = branchCount - 1;
            }
        }

        // 右キー：次の選択肢
        else if (m_Input.IsRightTrigger())
        {
            m_SelectedBranch++;

            if (m_SelectedBranch >= branchCount)
            {
                m_SelectedBranch = 0;
            }
        }

        // SPACE：決定
        if (m_Input.IsSpaceTrigger())
        {
            m_IsBranchSelecting = false;

            // カウントダウン開始
            m_IsBranchCountdown = true;
            m_BranchCountdownStart = GetNowCount();
        }

        return;
    }

    // 3秒カウントダウン
    if (m_IsBranchCountdown)
    {
        int elapsed = GetNowCount() - m_BranchCountdownStart;

        if (elapsed >= 3000)
        {
            // 停止していた時間をゲーム時間から除外
            m_StartTime += GetNowCount() - m_BranchPauseStart;

            m_IsBranchCountdown = false;

            // 分岐決定完了
            m_IsBranchDecided = true;

            // BGMは次のシーンへ移るため再開しない
        }

        return;
    }

    // ポーズ開始・ポーズ中の処理
    if (m_Pause.IsPaused())
    {
        PauseResult result = m_Pause.Update(m_Input);

        switch (result)
        {
        case PauseResult::Resume:

            // ゲーム時間を再開
            m_StartTime = GetNowCount() - (int)(m_CurrentTime * 1000.0f);

            // BGM再開
            m_Sound.PlayBGM();

            break;

        case PauseResult::Retry:

            m_IsRetry = true;
            return;

        case PauseResult::ReturnTitle:

            m_IsReturnTitle = true;
            return;

        case PauseResult::None:
            break;
        }

        // ポーズ中はゲームの処理を進めない
        return;
    }

    // ポーズ開始判定
    if (!m_IsWaitingStart && m_Input.IsPauseTrigger())
    {
        m_Pause.Start();

        // BGM停止
        m_Sound.StopBGM();

        return;
    }

    // ゲーム開始前の待機処理
    if (m_IsWaitingStart)
    {
        if (GetNowCount() - m_WaitStartTime >= 3000)
        {
            // 待機終了
            m_IsWaitingStart = false;

            // BGM再生開始
            m_Sound.PlayBGM();
            m_BGMStarted = true;

            // ゲーム時間の計測開始
            m_StartTime = GetNowCount();
            m_CurrentTime = 0.0f;
        }

        // 待機中はゲーム処理を進めない
        return;
    }
    
    // 経過時間(秒)
    m_CurrentTime = (GetNowCount() - m_StartTime) / 1000.0f;

    if (m_BGMStarted && m_Sound.IsBGMFinished())
    {
        m_Sound.StopBGM();

        // 曲終了 = ゲームクリア
        m_Enemy.Damage(m_Enemy.GetHP());

        return;
    }

    bool don = m_Input.IsDonTrigger();
    bool ka = m_Input.IsKaTrigger();

    if (don || ka)
    {
        // 押したキーのSE
        if (don)
        {
            m_SE.PlayDon();
        }
        else
        {
            m_SE.PlayKa();
        }

        // 現在の一番手前のノーツを取得
        Note* note = m_NoteManager.GetJudgeNote();

        if (note)
        {
            bool canHit = false;

            if (note->GetType() == RENDAN)
            {
                float startTime = note->GetHitTime();
                float endTime = startTime + note->GetDuration();

                if (m_CurrentTime >= startTime &&
                    m_CurrentTime <= endTime)
                {
                    note->AddRendanHit();
                }
            }

            switch (note->GetType())
            {
            case DON:
                canHit = don;
                break;

            case KA:
                canHit = ka;
                break;

            case ORANGE:
            case GREEN:
            case BLACK:
                canHit = don || ka;
                break;


            case BRANCH:
                canHit = don || ka;
                break;
            }

            if (canHit)
            {
                JudgeType judge = m_Judge.Judge(note->GetHitTime(), m_CurrentTime);

                switch (judge)
                {
                case PERFECT:

                    note->SetJudge(true);
                    m_LastJudge = PERFECT;

                    // 判定位置のスクリーン座標を3D座標に変換
                    VECTOR effectPos = ConvScreenPosToWorldPos(VGet(200.0f, 650.0f, 0.5f));

                    m_NoteHitEffect.Create(effectPos);

                    // スコア加算
                    m_Score += 1000;

                    // コンボ加算
                    m_Combo++;

                    // 最大コンボ更新
                    if (m_Combo > m_MaxCombo)
                    {
                        m_MaxCombo = m_Combo;
                    }

                    if (note->GetType() == ORANGE)
                    {
                        // プレイヤーの位置から弾を発射
                        VECTOR bulletPos = m_Player.GetPosition();

                        bulletPos.x += 30.0f;
                        bulletPos.y += 10.0f;

                        m_BulletManager.ShootPlayerBullet(bulletPos);
                    }
                    else if (note->GetType() == GREEN)
                    {
                        m_Player.Heal(30);
                    }
                    else if (note->GetType() == BRANCH)
                    {
                        m_IsBranchRequested = true;
                    }
                    else if (note->GetType() == BLACK)
                    {
                        // 敵の位置からプレイヤーへ弾を発射
                        VECTOR bulletPos = m_Enemy.GetPosition();

                        bulletPos.y += 10.0f;

                        m_BulletManager.ShootEnemyBullet(bulletPos, 0);

                        m_Combo = 0;
                    }

                    break;

                case GREAT:

                    note->SetJudge(true);
                    m_LastJudge = GREAT;

                    VECTOR greatEffectPos = ConvScreenPosToWorldPos(
                        VGet(200.0f, 650.0f, 0.5f)
                    );

                    m_NoteHitEffect.Create(greatEffectPos);

                    m_Score += 700;
                    m_Combo++;

                    if (m_Combo > m_MaxCombo)
                    {
                        m_MaxCombo = m_Combo;
                    }

                    if (note->GetType() == ORANGE)
                    {
                        // プレイヤーの位置から弾を発射
                        VECTOR bulletPos = m_Player.GetPosition();

                        bulletPos.x += 30.0f;
                        bulletPos.y += 10.0f;

                        m_BulletManager.ShootPlayerBullet(bulletPos);
                    }
                    else if (note->GetType() == GREEN)
                    {
                        m_Player.Heal(30);
                    }
                    else if (note->GetType() == BRANCH)
                    {
                        m_IsBranchRequested = true;
                    }
                    else if (note->GetType() == BLACK)
                    {
                        VECTOR bulletPos = m_Enemy.GetPosition();

                        bulletPos.y += 10.0f;

                        m_BulletManager.ShootEnemyBullet(bulletPos, 0);

                        m_Combo = 0;
                    }

                    break;

                case GOOD:

                    note->SetJudge(true);
                    m_LastJudge = GOOD;

                    VECTOR goodEffectPos = ConvScreenPosToWorldPos(
                        VGet(200.0f, 650.0f, 0.5f)
                    );

                    m_NoteHitEffect.Create(goodEffectPos);

                    m_Score += 500;
                    m_Combo++;

                    if (m_Combo > m_MaxCombo)
                    {
                        m_MaxCombo = m_Combo;
                    }

                    if (note->GetType() == ORANGE)
                    {
                        // プレイヤーの位置から弾を発射
                        VECTOR bulletPos = m_Player.GetPosition();

                        bulletPos.x += 30.0f;
                        bulletPos.y += 10.0f;

                        m_BulletManager.ShootPlayerBullet(bulletPos);
                    }
                    else if (note->GetType() == GREEN)
                    {
                        m_Player.Heal(30);
                    }
                    else if (note->GetType() == BRANCH)
                    {
                        m_IsBranchRequested = true;
                    }
                    else if (note->GetType() == BLACK)
                    {
                        VECTOR bulletPos = m_Enemy.GetPosition();

                        bulletPos.y += 10.0f;

                        m_BulletManager.ShootEnemyBullet(bulletPos, 0);

                        m_Combo = 0;
                    }

                    break;

                case NONE:
                    break;

                case MISS:

                    m_Combo = 0;

                    break;
                }
            }
        }
    }

    m_Camera.Update();

    // ステージ更新
    m_Skybox.Update();

    // プレイヤーの手動操作は停止
    // m_Player.Update();

    // プレイヤーを自動移動
    m_Player.AutoMove(1.0f / 60.0f);

    // 弾の移動
    m_BulletManager.Update();

    // 敵との当たり判定
    m_BulletManager.CheckEnemyCollision(m_Enemy);

    // プレイヤーとの当たり判定
    m_BulletManager.CheckPlayerCollision(m_Player);

    // 敵も自動移動させる場合
    m_Enemy.AutoMove(1.0f / 60.0f);

    if (m_Enemy.CanShoot())
    {
        //m_BulletManager.ShootEnemyBullet(m_Enemy.GetPosition(),m_Enemy.GetAttackLane());
    }

    m_BulletManager.Update();

    m_BulletManager.CheckEnemyCollision(m_Enemy);

    m_BulletManager.CheckPlayerCollision(m_Player);

    // MISSになるノーツを確認
    Note* missNote = m_NoteManager.GetJudgeNote();

    bool isBlackNote = false;

    if (missNote != nullptr)
    {
        isBlackNote = (missNote->GetType() == BLACK);
    }

    if (m_NoteManager.AutoMiss(m_CurrentTime))
    {
        m_LastJudge = MISS;

        // 黒いノーツ以外はMISS処理
        if (!isBlackNote)
        {
            // コンボをリセット
            m_Combo = 0;

            if (!m_Enemy.IsDead())
            {
                // 敵が生きている場合は弾だけ発射
                VECTOR bulletPos = m_Enemy.GetPosition();

                bulletPos.y += 10.0f;

                m_BulletManager.ShootEnemyBullet(bulletPos, 0);
            }
            else
            {
                // 敵を倒した後は直接10ダメージ
                m_Player.Damage(10);
            }
        }
    }

    if (m_Player.IsDead())
    {
        // GameOverSceneへ
    }

    m_NoteManager.Update(m_CurrentTime);
    m_NoteHitEffect.Update();
}

void GameScene::Draw()
{
    // ステージ描画
    m_Skybox.Draw();

    m_Player.Draw();

    m_Enemy.Draw();

    m_BulletManager.Draw();

    // 半透明のレーン
    SetDrawBlendMode(DX_BLENDMODE_ALPHA, 150);

    DrawBox(0, 610, 1600, 690,GetColor(60, 60, 60),TRUE);

    // 描画モードを元に戻す
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

    if (m_Input.IsDon())
    {
        DrawCircle(200,650,40,GetColor(255, 80, 80),TRUE);
    }

    if (m_Input.IsKa())
    {
        DrawCircle(200,650,40,GetColor(80, 160, 255),TRUE);
    }

    // 判定ライン
    DrawBox(198,610,202,690,GetColor(255, 255, 255),TRUE);

    // 判定枠
    DrawCircle(200,650,45,GetColor(255, 255, 255),FALSE);

    // ノーツ
    if (!m_IsWaitingStart)
    {
        m_NoteManager.Draw();
    }

    int judgeColor = GetColor(255, 255, 255);

    if (m_Input.IsDonTrigger())
    {
        judgeColor = GetColor(255, 0, 0);
    }
    else if (m_Input.IsKa())
    {
        judgeColor = GetColor(0, 128, 255);
    }

    DrawCircle(200,650,40,judgeColor,FALSE);

    //DrawFormatString(300,100,GetColor(255, 255, 255),"GameScene");

    //m_NoteManager.Draw();

    switch (m_LastJudge)
    {
    case PERFECT:
        DrawString(185, 550, "PERFECT", GetColor(255, 255, 0));
        break;

    case GREAT:
        DrawString(185, 550, "GREAT", GetColor(0, 255, 0));
        break;

    case GOOD:
        DrawString(185, 550, "GOOD", GetColor(0, 255, 255));
        break;

    case MISS:
        DrawString(185, 550, "MISS", GetColor(255, 0, 0));
        break;
    }

    Note* note = m_NoteManager.GetFirstNote();

    if (note)
    {
        //DrawFormatString(20,50,GetColor(255, 255, 255),"Now : %.2f",m_CurrentTime);

        //DrawFormatString(20,70,GetColor(255, 255, 255),"Hit : %.2f",note->GetHitTime());

        //DrawFormatString(20,90,GetColor(255, 255, 255),"Diff : %.2f",fabs(note->GetHitTime() - m_CurrentTime));
    }

    // HPゲージ背景
    DrawBox(20,20,320,50,GetColor(80, 80, 80),TRUE);

    // HP
    DrawBox(20,20,20 + m_Player.GetHP() * 3,50,GetColor(0, 255, 0),TRUE);

    // 枠
    DrawBox(20,20,320,50,GetColor(255, 255, 255),FALSE);

    DrawFormatString(330,25,GetColor(255, 255, 255),"%d / 100",m_Player.GetHP());

    // 敵のHPゲージ背景
    DrawBox(1280, 20, 1580, 50, GetColor(80, 80, 80), TRUE);

    // 敵のHP情報
    int enemyHP = m_Enemy.GetHP();
    int enemyMaxHP = m_Enemy.GetMaxHP();

    // HP割合を計算
    float enemyHPRate = (float)enemyHP / enemyMaxHP;

    // ゲージの長さを計算
    int enemyGaugeWidth = (int)(300 * enemyHPRate);

    // 敵のHPゲージ
    DrawBox(1280, 20,1280 + enemyGaugeWidth, 50,GetColor(255, 0, 0), TRUE);

    // 枠
    DrawBox(1280, 20, 1580, 50, GetColor(255, 255, 255), FALSE);

    // 敵の名前とHP表示
    DrawString(1280, 55, "ENEMY", GetColor(255, 255, 255));

    DrawFormatString(1450, 55,GetColor(255, 255, 255),"%d / %d",enemyHP, enemyMaxHP);

    // スコア表示
    DrawFormatString(1300, 50, GetColor(255, 255, 255),"SCORE : %d", m_Score);

    // コンボ表示
    DrawFormatString(1300, 90, GetColor(255, 255, 0),"COMBO : %d", m_Combo);

    // 最大コンボ表示
    DrawFormatString(1300, 130, GetColor(0, 255, 255),"MAX COMBO : %d", m_MaxCombo);
    
    Note* debugNote = m_NoteManager.GetJudgeNote();

    // 分岐選択画面
    if (m_IsBranchSelecting)
    {
        DrawBox(400, 300, 1200, 600,
            GetColor(20, 20, 50), TRUE);

        DrawString(700, 350, "BRANCH SELECT",
            GetColor(255, 255, 0));

        int selectColor = GetColor(255, 255, 0);
        int normalColor = GetColor(180, 180, 180);

        if (m_Difficulty == 0)
        {
            // EASY：4択

            DrawString(450, 450, "ゲームクリア",
                m_SelectedBranch == 0 ? selectColor : normalColor);

            DrawString(630, 450, "普通",
                m_SelectedBranch == 1 ? selectColor : normalColor);

            DrawString(800, 450, "むずかしい",
                m_SelectedBranch == 2 ? selectColor : normalColor);

            DrawString(1030, 450, "ボス戦",
                m_SelectedBranch == 3 ? selectColor : normalColor);
        }
        else if (m_Difficulty == 1)
        {
            // NORMAL：3択

            DrawString(520, 450, "ゲームクリア",
                m_SelectedBranch == 0 ? selectColor : normalColor);

            DrawString(750, 450, "むずかしい",
                m_SelectedBranch == 1 ? selectColor : normalColor);

            DrawString(1000, 450, "ボス戦",
                m_SelectedBranch == 2 ? selectColor : normalColor);
        }
        else
        {
            // HARD：2択

            DrawString(600, 450, "ゲームクリア",
                m_SelectedBranch == 0 ? selectColor : normalColor);

            DrawString(950, 450, "ボス戦",
                m_SelectedBranch == 1 ? selectColor : normalColor);
        }

        DrawString(600, 540, "LEFT / RIGHT : SELECT",
            GetColor(255, 255, 255));

        DrawString(650, 570, "SPACE : DECIDE",
            GetColor(255, 255, 255));
    }

    // 再開カウントダウン
    if (m_IsBranchCountdown)
    {
        int elapsed = GetNowCount() - m_BranchCountdownStart;

        int count = (3000 - elapsed + 999) / 1000;

        if (count > 0)
        {
            DrawFormatString(750, 400,GetColor(255, 255, 0), "%d", count);
        }
    }

    // ポーズ画面
    m_Pause.Draw();

    m_NoteHitEffect.Draw();
}

void GameScene::End()
{
    // BGMを停止
    m_Sound.StopBGM();

    m_Sound.End();
    m_SE.End();

    m_Enemy.End();

    // ステージ解放
    m_Skybox.End();
}

bool GameScene::IsGameClear() const
{
    return false;
}

bool GameScene::IsGameOver() const
{
    return m_Player.IsDead();
}

// 分岐選択が完了したか
bool GameScene::IsBranchDecided() const
{
    return m_IsBranchDecided;
}

// 選択した分岐先を取得
int GameScene::GetSelectedBranch() const
{
    return m_SelectedBranch;
}

bool GameScene::IsRetry() const
{
    return m_IsRetry;
}

bool GameScene::IsReturnTitle() const
{
    return m_IsReturnTitle;
}