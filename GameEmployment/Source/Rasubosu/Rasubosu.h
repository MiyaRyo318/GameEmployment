#pragma once
#include "DxLib.h"

class Rasubosu
{
private:
    int m_Model;

    VECTOR m_Position;
    VECTOR m_Rotation;
    VECTOR m_Scale;

    // “oê‰‰o
    VECTOR m_TargetPosition;
    bool m_IsEntering;
    float m_EnterSpeed;

    // HPŠÇ—
    int m_HP;
    int m_MaxHP;

    // “–‚½‚è”»’è
    float m_CollisionRadius;

public:
    Rasubosu();

    void Init();
    void Update();
    void Draw();
    void Release();

    // HPŠÖ˜A
    void Damage(int damage);
    int GetHP() const;
    int GetMaxHP() const;
    bool IsDead() const;

    // “–‚½‚è”»’èŠÖ˜A
    VECTOR GetPosition() const;
    float GetCollisionRadius() const;
};
