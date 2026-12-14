#include "Enemy.h"
#include "DxLib.h"
#include <cstdlib>

Enemy::Enemy()
{
    m_Model = -1;

    m_Position = VGet(200.0f, 80.0f, 0.0f);
    m_Rotation = VGet(0.0f, DX_PI_F / 2.0f, 0.0f);
    m_Scale = VGet(30.0f, 30.0f, 30.0f);

    m_AttackLane = 0;
    m_AttackTimer = 0;

    m_IsDead = false;

    m_MaxHP = 100;
    m_HP = m_MaxHP;

    m_MoveLane = 0;
    m_MoveTimer = 180;

    m_CollisionRadius = 50.0f;

    m_ShootTimer = 120;
}

void Enemy::Init(int difficulty)
{
    const char* modelPath = "Data/Enemy/Enemy.x";

    // 普通難易度
    if (difficulty == 1)
    {
        modelPath = "Data/Enemy/Untitled.x";
    }
    // 難しい難易度
    else if (difficulty == 2)
    {
        modelPath = "Data/Enemy/hardenemy.x";
    }

    m_Model = MV1LoadModel(modelPath);

    if (m_Model == -1)
    {
        MessageBox(nullptr, "Enemy.x の読み込みに失敗しました", "Enemy Error", MB_OK);
        return;
    }

    m_Position = VGet(600.0f, 80.0f, 0.0f);

    // 難しい難易度だけ敵の向きを反転
    if (difficulty == 2)
    {
        m_Rotation = VGet(0.0f, -53.5f + DX_PI_F, 0.0f);
    }
    else
    {
        m_Rotation = VGet(0.0f, -53.5f, 0.0f);
    }

    m_Scale = VGet(20.0f, 20.0f, 20.0f);

    // 出現中
    m_IsEntering = true;

    // 出現時の移動速度
    m_EnterSpeed = 250.0f;

    MV1SetPosition(m_Model, m_Position);
    MV1SetRotationXYZ(m_Model, m_Rotation);
    MV1SetScale(m_Model, m_Scale);

    m_AttackTimer = 180;
    m_MoveLane = 0;
    m_MoveTimer = 180;
    m_ShootTimer = 120;

    m_IsDead = false;

    // 難易度によって敵の最大HPを変更
    if (difficulty == 0)
    {
        m_MaxHP = 50;   // 簡単
    }
    else if (difficulty == 1)
    {
        m_MaxHP = 100;  // 普通
    }
    else if (difficulty == 2)
    {
        m_MaxHP = 120;  // 難しい
    }

    m_HP = m_MaxHP;
}

void Enemy::Update()
{
}

void Enemy::StartAttack()
{
    m_AttackLane = rand() % 3 - 1;
}

void Enemy::Draw()
{
    // 倒された敵は描画しない
    if (m_Model != -1 && !m_IsDead)
    {
        MV1DrawModel(m_Model);
    }
}

void Enemy::End()
{
    if (m_Model != -1)
    {
        MV1DeleteModel(m_Model);
        m_Model = -1;
    }
}

int Enemy::GetAttackLane() const
{
    return m_AttackLane;
}

void Enemy::Damage(int damage)
{
    if (m_IsDead) return;

    // HPを減らす
    m_HP -= damage;

    // HPが0以下になったら倒す
    if (m_HP <= 0)
    {
        m_HP = 0;
        m_IsDead = true;
    }
}

int Enemy::GetHP() const
{
    return m_HP;
}

int Enemy::GetMaxHP() const
{
    return m_MaxHP;
}

bool Enemy::IsDead() const
{
    return m_IsDead;
}

VECTOR Enemy::GetPosition() const
{
    return m_Position;
}

float Enemy::GetCollisionRadius() const
{
    return m_CollisionRadius;
}

bool Enemy::CanShoot()
{
    if (m_IsDead) return false;

    m_ShootTimer--;

    if (m_ShootTimer <= 0)
    {
        StartAttack();
        m_ShootTimer = 120;
        return true;
    }

    return false;
}

void Enemy::AutoMove(float deltaTime)
{
    if (m_IsDead) return;

    if (m_IsEntering)
    {
        // 左方向へ移動
        m_Position.x -= m_EnterSpeed * deltaTime;

        // 目的地に到着
        if (m_Position.x <= 120.0f)
        {
            m_Position.x = 120.0f;
            m_IsEntering = false;
        }

        // モデルの位置を更新
        if (m_Model != -1)
        {
            MV1SetPosition(m_Model, m_Position);
        }
    }
}

void Enemy::Respawn()
{
    // 生存状態に戻す
    m_IsDead = false;

    // 画面右側の外に配置
    m_Position = VGet(600.0f, 80.0f, 0.0f);

    // 再び登場中にする
    m_IsEntering = true;

    // 移動速度
    m_EnterSpeed = 250.0f;

    // モデルの位置を更新
    if (m_Model != -1)
    {
        MV1SetPosition(m_Model, m_Position);
    }

    // 攻撃タイマーをリセット
    m_ShootTimer = 120;
}