#include "BossScene.h"
#include "DxLib.h"
#include "../Note/NoteManager.h"
#include "../Bullet/BulletManager.h"

BossScene::BossScene()
{
    m_StartTime = 0;
    m_CurrentTime = 0.0f;

    m_IsWaitingStart = true;
    m_WaitStartTime = 0;

    m_Score = 0;
    m_Combo = 0;
    m_MaxCombo = 0;

    m_LastJudge = NONE;
}

void BossScene::Init()
{
    // カメラ
    m_Camera.Init();

    // 宇宙背景
    m_Utyuu.Init();

    // ラスボス
    m_Rasubosu.Init();

    // プレイヤー
    m_Player.Init();

    // 弾の初期化
    m_BulletManager.Init();

    // ラスボス専用譜面
    m_NoteManager.Init("Data/Score/test_rasubosu.txt");

    printfDx("BOSS NOTE INIT COMPLETE\n");

    // ノーツヒットエフェクト
    m_LastJudge = NONE;

    // スコア・コンボ
    m_Score = 0;
    m_Combo = 0;
    m_MaxCombo = 0;

    // 3秒間の開始待ち
    m_IsWaitingStart = true;
    m_WaitStartTime = GetNowCount();

    // ゲーム時間
    m_StartTime = 0;
    m_CurrentTime = 0.0f;
}

void BossScene::Update()
{
    m_Input.Update();

    m_Camera.Update();

    m_Utyuu.Update();

    // ゲーム開始前の3秒待機
    if (m_IsWaitingStart)
    {
        if (GetNowCount() - m_WaitStartTime >= 3000)
        {
            m_IsWaitingStart = false;

            m_StartTime = GetNowCount();
            m_CurrentTime = 0.0f;
        }

        return;
    }

    // ラスボス登場・更新
    m_Rasubosu.Update();

    // 経過時間
    m_CurrentTime =
        (GetNowCount() - m_StartTime) / 1000.0f;

    // DON・KA入力
    bool don = m_Input.IsDonTrigger();
    bool ka = m_Input.IsKaTrigger();

    if (don || ka)
    {
        // 現在判定対象のノーツ
        Note* note = m_NoteManager.GetJudgeNote();

        if (note != nullptr)
        {
            bool canHit = false;

            // 連打ノーツ
            if (note->GetType() == RENDAN)
            {
                float startTime = note->GetHitTime();
                float endTime =
                    startTime + note->GetDuration();

                if (m_CurrentTime >= startTime &&
                    m_CurrentTime <= endTime)
                {
                    note->AddRendanHit();
                }
            }

            // ノーツの種類に応じて入力判定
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
            case RENDAN:
            case BRANCH:
            case BLACK:
                canHit = don || ka;
                break;
            }

            if (canHit)
            {
                JudgeType judge =
                    m_Judge.Judge(
                        note->GetHitTime(),
                        m_CurrentTime
                    );

                switch (judge)
                {
                case PERFECT:
                case GREAT:
                case GOOD:
                {
                    note->SetJudge(true);
                    m_LastJudge = judge;

                    // 判定位置にエフェクト
                    VECTOR effectPos =
                        ConvScreenPosToWorldPos(
                            VGet(200.0f, 650.0f, 0.5f)
                        );

                    m_NoteHitEffect.Create(effectPos);

                    // スコア加算
                    if (judge == PERFECT)
                    {
                        m_Score += 1000;
                    }
                    else if (judge == GREAT)
                    {
                        m_Score += 700;
                    }
                    else
                    {
                        m_Score += 500;
                    }

                    // コンボ加算
                    m_Combo++;

                    if (m_Combo > m_MaxCombo)
                    {
                        m_MaxCombo = m_Combo;
                    }

                    // オレンジノーツ：プレイヤーがボスを攻撃
                    if (note->GetType() == ORANGE)
                    {
                        VECTOR bulletPos = m_Player.GetPosition();

                        bulletPos.x += 30.0f;
                        bulletPos.y += 10.0f;

                        m_BulletManager.ShootPlayerBullet(bulletPos);
                    }

                    // 黒ノーツ：ボスがプレイヤーを攻撃
                    else if (note->GetType() == BLACK)
                    {
                        if (!m_Rasubosu.IsDead())
                        {
                            // ボスの弾の発射位置は変更前の座標に固定
                            VECTOR bulletPos = VGet(200.0f, 90.0f, 0.0f);

                            m_BulletManager.ShootEnemyBullet(bulletPos, 0);
                        }

                        m_Combo = 0;
                    }

                    // 緑ノーツはプレイヤーを回復
                    if (note->GetType() == GREEN)
                    {
                        m_Player.Heal(30);
                    }

                    break;
                }

                case MISS:
                    m_Combo = 0;
                    m_LastJudge = MISS;
                    break;

                case NONE:
                    break;
                }
            }
        }
    }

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

        // 黒ノーツ以外はコンボリセット
        if (!isBlackNote)
        {
            m_Combo = 0;
        }
        else
        {
            // 黒ノーツを叩かなかった場合は弾を発射しない
            // 何もしない
        }

        // 黒ノーツ以外をMISSした場合にボスが攻撃
        if (!isBlackNote && !m_Rasubosu.IsDead())
        {
            VECTOR bulletPos = VGet(200.0f, 90.0f, 0.0f);

            m_BulletManager.ShootEnemyBullet(bulletPos, 0);
        }
    }
    // プレイヤー自動移動
    m_Player.AutoMove(1.0f / 60.0f);

    // 弾の更新
    m_BulletManager.Update();

    // プレイヤーの弾とボスの当たり判定
    m_BulletManager.CheckRasubosuCollision(m_Rasubosu);

    // ボスの弾とプレイヤーの当たり判定
    m_BulletManager.CheckPlayerCollision(m_Player);

    // ノーツ更新
    m_NoteManager.Update(m_CurrentTime);

    // エフェクト更新
    m_NoteHitEffect.Update();
}

void BossScene::Draw()
{

    DrawString(
        20, 20,
        "BOSSSCENE DRAW TEST",
        GetColor(255, 0, 0)
    );

    // 宇宙背景
    m_Utyuu.Draw();

    // ラスボス
    m_Rasubosu.Draw();

    // プレイヤー
    m_Player.Draw();

    // 弾
    m_BulletManager.Draw();

    // 半透明のレーン
    SetDrawBlendMode(DX_BLENDMODE_ALPHA, 150);

    DrawBox(
        0, 610, 1600, 690,
        GetColor(60, 60, 60),
        TRUE
    );

    // 描画モードを元に戻す
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

    if (m_Input.IsDon())
    {
        DrawCircle(
            200, 650, 40,
            GetColor(255, 80, 80),
            TRUE
        );
    }

    if (m_Input.IsKa())
    {
        DrawCircle(
            200, 650, 40,
            GetColor(80, 160, 255),
            TRUE
        );
    }

    // 判定ライン
    DrawBox(
        198, 610, 202, 690,
        GetColor(255, 255, 255),
        TRUE
    );

    // 判定枠（外側）
    DrawCircle(
        200, 650, 45,
        GetColor(255, 255, 255),
        FALSE
    );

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

    // 判定枠（内側）
    DrawCircle(
        200, 650, 40,
        judgeColor,
        FALSE
    );

    // ノーツ
    if (!m_IsWaitingStart)
    {
        m_NoteManager.Draw();

        // デバッグ表示
        DrawFormatString(
            20, 160,
            GetColor(255, 255, 0),
            "TIME : %.2f",
            m_CurrentTime
        );

        Note* debugNote = m_NoteManager.GetFirstNote();

        if (debugNote != nullptr)
        {
            DrawFormatString(
                20, 190,
                GetColor(255, 255, 0),
                "NOTE X : %.1f",
                debugNote->GetX()
            );

            DrawFormatString(
                20, 220,
                GetColor(255, 255, 0),
                "NOTE HIT TIME : %.2f",
                debugNote->GetHitTime()
            );
        }
        else
        {
            DrawString(
                20, 190,
                "NO NOTES",
                GetColor(255, 0, 0)
            );
        }
    }

    // 判定結果
    switch (m_LastJudge)
    {
    case PERFECT:
        DrawString(185, 550, "PERFECT",
            GetColor(255, 255, 0));
        break;

    case GREAT:
        DrawString(185, 550, "GREAT",
            GetColor(0, 255, 0));
        break;

    case GOOD:
        DrawString(185, 550, "GOOD",
            GetColor(0, 255, 255));
        break;

    case MISS:
        DrawString(185, 550, "MISS",
            GetColor(255, 0, 0));
        break;
    }

    // HPゲージ
    DrawBox(20, 20, 320, 50,
        GetColor(80, 80, 80), TRUE);

    DrawBox(
        20, 20,
        20 + m_Player.GetHP() * 3, 50,
        GetColor(0, 255, 0), TRUE
    );

    DrawBox(20, 20, 320, 50,
        GetColor(255, 255, 255), FALSE);

    // スコア
    DrawFormatString(
        1300, 50, GetColor(255, 255, 255),
        "SCORE : %d", m_Score
    );

    // コンボ
    DrawFormatString(
        1300, 90, GetColor(255, 255, 0),
        "COMBO : %d", m_Combo
    );

    // 最大コンボ
    DrawFormatString(
        1300, 130, GetColor(0, 255, 255),
        "MAX COMBO : %d", m_MaxCombo
    );

    // ボスHPゲージ背景
    DrawBox(
        1280, 20, 1580, 50,
        GetColor(80, 80, 80), TRUE
    );

    // ボスHP
    int bossHP = m_Rasubosu.GetHP();
    int bossMaxHP = m_Rasubosu.GetMaxHP();

    // HP割合
    float bossHPRate = (float)bossHP / bossMaxHP;

    // ゲージ幅
    int bossGaugeWidth = (int)(300 * bossHPRate);

    // ボスHPゲージ
    DrawBox(
        1280, 20,
        1280 + bossGaugeWidth, 50,
        GetColor(255, 0, 0), TRUE
    );

    // 枠
    DrawBox(
        1280, 20, 1580, 50,
        GetColor(255, 255, 255), FALSE
    );

    // ボス名とHP
    DrawString(
        1280, 55,
        "BOSS",
        GetColor(255, 255, 255)
    );

    DrawFormatString(
        1450, 55,
        GetColor(255, 255, 255),
        "%d / %d",
        bossHP, bossMaxHP
    );

    // 開始待機
    if (m_IsWaitingStart)
    {
        int elapsed = GetNowCount() - m_WaitStartTime;
        int count = 3 - elapsed / 1000;

        if (count > 0)
        {
            DrawFormatString(
                780, 400, GetColor(255, 255, 0),
                "%d", count
            );
        }
    }

    // ヒットエフェクト
    m_NoteHitEffect.Draw();
}

void BossScene::End()
{
    m_BulletManager.End();

    m_Player.End();
    m_Rasubosu.Release();
    m_Utyuu.End();
}