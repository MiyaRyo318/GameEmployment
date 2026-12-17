
#include "Rasubosu.h"

Rasubosu::Rasubosu()
{
    m_Model = -1;

    m_Position = VGet(0.0f, 0.0f, 0.0f);
    m_Rotation = VGet(0.0f, 0.0f, 0.0f);
    m_Scale = VGet(1.0f, 1.0f, 1.0f);

    m_IsEntering = false;
    m_EnterSpeed = 250.0f;

    m_MaxHP = 300;
    m_HP = m_MaxHP;

    m_CollisionRadius = 50.0f;
}

void Rasubosu::Init()
{
    m_HP = m_MaxHP;

    m_Model = MV1LoadModel("Data/Enemy/Rasubosu.x");

    if (m_Model == -1)
    {
        printfDx("Rasubosu.x LOAD FAILED\n");
        return;
    }

    printfDx("Rasubosu.x LOAD SUCCESS\n");

    m_TargetPosition = VGet(300.0f, 80.0f, 0.0f);
    m_Position = m_TargetPosition;

    m_Rotation = VGet(
        0.0f,
        -53.5f - DX_PI_F / 2.0f,
        0.0f
    );

    m_Scale = VGet(20.0f, 20.0f, 20.0f);

    m_IsEntering = false;

    MV1SetPosition(m_Model, m_Position);
    MV1SetRotationXYZ(m_Model, m_Rotation);
    MV1SetScale(m_Model, m_Scale);
}

void Rasubosu::Update()
{
}

void Rasubosu::Draw()
{
    if (m_Model != -1 && !IsDead())
    {
        MV1DrawModel(m_Model);
    }
}

void Rasubosu::Release()
{
    if (m_Model != -1)
    {
        MV1DeleteModel(m_Model);
        m_Model = -1;
    }
}

// É_ÉÅÅ[ÉW
void Rasubosu::Damage(int damage)
{
    m_HP -= damage;

    if (m_HP < 0)
    {
        m_HP = 0;
    }
}

// HPéÊìæ
int Rasubosu::GetHP() const
{
    return m_HP;
}

// ç≈ëÂHPéÊìæ
int Rasubosu::GetMaxHP() const
{
    return m_MaxHP;
}

// åÇîjîªíË
bool Rasubosu::IsDead() const
{
    return m_HP <= 0;
}

// à íuéÊìæ
VECTOR Rasubosu::GetPosition() const
{
    return m_Position;
}

// ìñÇΩÇËîªíËîºåaéÊìæ
float Rasubosu::GetCollisionRadius() const
{
    return m_CollisionRadius;
}
