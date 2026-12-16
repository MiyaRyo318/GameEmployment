#include "Rasubosu.h"

Rasubosu::Rasubosu()
{
    m_Model = -1;

    m_Position = VGet(0.0f, 0.0f, 0.0f);
    m_Rotation = VGet(0.0f, 0.0f, 0.0f);
    m_Scale = VGet(1.0f, 1.0f, 1.0f);

    m_IsEntering = false;
    m_EnterSpeed = 250.0f;
}

void Rasubosu::Init()
{
    m_Model = MV1LoadModel("Data/Enemy/Rasubosu.x");

    if (m_Model == -1)
    {
        printfDx("Rasubosu.x LOAD FAILED\n");
        return;
    }

    printfDx("Rasubosu.x LOAD SUCCESS\n");

    // ラスボスの位置
    m_Position = VGet(200.0f, 80.0f, 0.0f);

    m_Rotation = VGet(
        0.0f,
        -53.5f - DX_PI_F / 2.0f,
        0.0f
    );

    // 通常敵と同じ大きさ
    m_Scale = VGet(20.0f, 20.0f, 20.0f);


    MV1SetPosition(m_Model, m_Position);
    MV1SetRotationXYZ(m_Model, m_Rotation);
    MV1SetScale(m_Model, m_Scale);
}

void Rasubosu::Update()
{
    // 後でボスの動きを追加する
}

void Rasubosu::Draw()
{
    if (m_Model != -1)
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
