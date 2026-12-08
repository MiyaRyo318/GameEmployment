#include "Sougen.h"
#include "DxLib.h"

Sougen::Sougen()
{
    m_Model = -1;

    m_Position = VGet(0.0f, 0.0f, 0.0f);

    m_Rotation = VGet(0.0f, 0.0f, 0.0f);

    m_Scale = VGet(1.0f, 1.0f, 1.0f);
}

void Sougen::Init()
{
    m_Model = MV1LoadModel("Data/Stage/Sougen.x");

    
    if (m_Model == -1)
    {
        MessageBox(
            nullptr,
            "Sougen.x ÇÃì«Ç›çûÇ›Ç…é∏îsÇµÇ‹ÇµÇΩ",
            "Sougen Error",
            MB_OK
        );

        return;
    }

    MV1SetPosition(m_Model, m_Position);

    MV1SetRotationXYZ(m_Model, m_Rotation);

    MV1SetScale(m_Model, m_Scale);
}

void Sougen::Update()
{

}

void Sougen::Draw()
{
    if (m_Model != -1)
    {
        MV1DrawModel(m_Model);
    }
}

void Sougen::End()
{
    if (m_Model != -1)
    {
        MV1DeleteModel(m_Model);
        m_Model = -1;
    }
}
