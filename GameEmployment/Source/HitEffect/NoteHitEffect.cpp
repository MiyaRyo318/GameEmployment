#include "NoteHitEffect.h"
#include <cmath>

NoteHitEffect::NoteHitEffect()
{
    m_Position = VGet(0, 0, 0);
    m_Radius = 0.0f;
    m_Alpha = 255.0f;
    m_Dead = true;
}

void NoteHitEffect::Create(VECTOR position)
{
    m_Position = position;
    m_Radius = 5.0f;
    m_Alpha = 255.0f;
    m_Dead = false;
}

void NoteHitEffect::Update()
{
    if (m_Dead) return;

    m_Radius += 2.0f;
    m_Alpha -= 4.0f;

    if (m_Alpha <= 0.0f)
    {
        m_Dead = true;
    }
}

void NoteHitEffect::Draw()
{
    if (m_Dead) return;

    const int SEGMENTS = 48;

    SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)m_Alpha);

    for (int i = 0; i < SEGMENTS; i++)
    {
        float angle1 = DX_PI_F * 2.0f * i / SEGMENTS;
        float angle2 = DX_PI_F * 2.0f * (i + 1) / SEGMENTS;

        VECTOR p1 = VGet(
            m_Position.x + cosf(angle1) * m_Radius,
            m_Position.y + sinf(angle1) * m_Radius,
            m_Position.z
        );

        VECTOR p2 = VGet(
            m_Position.x + cosf(angle2) * m_Radius,
            m_Position.y + sinf(angle2) * m_Radius,
            m_Position.z
        );

        DrawLine3D(p1, p2, GetColor(0, 200, 255));
    }

    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

bool NoteHitEffect::IsDead() const
{
    return m_Dead;
}