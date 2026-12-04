
#include "HitEffect.h"
#include <cstdlib>

HitEffect::HitEffect()
{
    m_Dead = true;
}

void HitEffect::Create(VECTOR position)
{
    m_Particles.clear();

    m_Dead = false;

    // 火花を12個生成
    for (int i = 0; i < 12; i++)
    {
        Particle p;

        p.position = position;

        // ランダムな方向へ飛ばす
        p.velocity = VGet(
            (rand() % 100 - 50) / 10.0f,
            (rand() % 100 - 50) / 10.0f,
            (rand() % 100 - 50) / 10.0f
        );

        p.radius = 5.0f;

        // 約0.3秒表示
        p.life = 20;

        m_Particles.push_back(p);
    }
}

void HitEffect::Update()
{
    if (m_Dead)
    {
        return;
    }

    for (auto& p : m_Particles)
    {
        if (p.life <= 0)
        {
            continue;
        }

        // 移動
        p.position.x += p.velocity.x;
        p.position.y += p.velocity.y;
        p.position.z += p.velocity.z;

        // 重力
        p.velocity.y -= 0.15f;

        // 徐々に小さくする
        p.radius -= 0.2f;

        // 寿命
        p.life--;
    }

    // 全ての火花が消えたら終了
    bool allDead = true;

    for (const auto& p : m_Particles)
    {
        if (p.life > 0)
        {
            allDead = false;
            break;
        }
    }

    if (allDead)
    {
        m_Dead = true;
    }
}

void HitEffect::Draw()
{
    if (m_Dead)
    {
        return;
    }

    for (const auto& p : m_Particles)
    {
        if (p.life <= 0)
        {
            continue;
        }

        // オレンジ色から黄色の火花
        int color = GetColor(
            255,
            100 + p.life * 7,
            0
        );

        DrawSphere3D(
            p.position,
            p.radius,
            8,
            color,
            color,
            TRUE
        );
    }
}

bool HitEffect::IsDead() const
{
    return m_Dead;
}
