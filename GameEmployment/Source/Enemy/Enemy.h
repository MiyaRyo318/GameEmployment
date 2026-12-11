#pragma once
#include "DxLib.h"

class Enemy
{
public:

    Enemy();

    void Init(int difficulty);
    void Update();
    void Draw();
    void End();

    void StartAttack();
    int GetAttackLane() const;

    // “G‚Ö‚ÌUŒ‚
    void Damage(int damage);
    int GetHP() const;
    bool IsDead() const;

    int GetMaxHP() const;

    // “G‚ğ•œŠˆ‚³‚¹‚é
    void Respawn();

    // “–‚½‚è”»’è
    VECTOR GetPosition() const;
    float GetCollisionRadius() const;

    bool CanShoot();
    void AutoMove(float deltaTime);

private:

    // 3Dƒ‚ƒfƒ‹
    int m_Model;

    // “G‚ÌˆÊ’u
    VECTOR m_Position;

    // oŒ»‚ÌˆÚ“®
    bool m_IsEntering;
    float m_EnterSpeed;

    // “G‚Ì‰ñ“]
    VECTOR m_Rotation;

    // “G‚Ì‘å‚«‚³
    VECTOR m_Scale;

    int m_AttackLane;
    int m_AttackTimer;

    // “G‚ª“|‚³‚ê‚½‚©‚Ç‚¤‚©
    bool m_IsDead;

    // “G‚ÌHP
    int m_MaxHP;
    int m_HP;

    int m_MoveLane;
    int m_MoveTimer;

    float m_CollisionRadius;

    int m_ShootTimer;
};
