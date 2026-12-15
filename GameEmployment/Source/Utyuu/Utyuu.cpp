#include "Utyuu.h"
#include "DxLib.h"

Utyuu::Utyuu()
{
    m_Model = -1;

    m_Position = VGet(0.0f, 0.0f, 0.0f);

    m_Rotation = VGet(0.0f, 0.0f, 0.0f);

    m_Scale = VGet(20.0f, 20.0f, 20.0f);
}

void Utyuu::Init()
{
    m_Model = MV1LoadModel("Data/Stage/Utyuu.x");

    if (m_Model == -1)
    {
        MessageBox(NULL,"Utyuu.x ÇÃì«Ç›çûÇ›Ç…é∏îsÇµÇ‹ÇµÇΩ","Utyuu Error",MB_OK);

        return;
    }

    MV1SetPosition(m_Model, m_Position);

    MV1SetRotationXYZ(m_Model, m_Rotation);

    MV1SetScale(m_Model, m_Scale);
}

void Utyuu::Update()
{
}

void Utyuu::Draw()
{
    if (m_Model != -1)
    {
        MV1DrawModel(m_Model);
    }
}

void Utyuu::End()
{
    if (m_Model != -1)
    {
        MV1DeleteModel(m_Model);
        m_Model = -1;
    }
}