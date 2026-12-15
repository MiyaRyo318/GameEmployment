#pragma once
#include "DxLib.h"

class NoteHitEffect
{
public:
    NoteHitEffect();

    void Create(VECTOR position);
    void Update();
    void Draw();

    bool IsDead() const;

private:
    VECTOR m_Position;
    float m_Radius;
    float m_Alpha;
    bool m_Dead;
};