#include "Utyuu.h"
#include "DxLib.h"

Utyuu::Utyuu()
{
    m_Model = -1;

    m_Position = VGet(0.0f, 0.0f, 0.0f);
    m_Rotation = VGet(0.0f, 0.0f, 0.0f);
    m_Scale = VGet(7.0f, 7.0f, 7.0f);
}

void Utyuu::Init()
{
    m_Model = MV1LoadModel("Data/Stage/Utyuu.x");

    if (m_Model == -1)
    {
        MessageBox(NULL,"Utyuu.x ÇÃì«Ç›çûÇ›Ç…é∏îsÇµÇ‹ÇµÇΩ","Utyuu Error",MB_OK);

        return;
    }

    MessageBox(NULL,"Utyuu.x LOAD SUCCESS","Utyuu",MB_OK);

    MV1SetPosition(m_Model, VGet(0.0f, 0.0f, 0.0f));
    MV1SetRotationXYZ(m_Model, VGet(0.0f, 0.0f, 0.0f));
    MV1SetScale(m_Model, VGet(1.0f, 1.0f, 1.0f));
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