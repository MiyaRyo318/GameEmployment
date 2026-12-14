#include "BossScene.h"
#include "DxLib.h"

void BossScene::Init()
{
    m_Camera.Init();

    m_Utyuu.Init();
}

void BossScene::Update()
{
    m_Camera.Update();

    m_Utyuu.Update();
}

void BossScene::Draw()
{
    m_Utyuu.Draw();

    DrawString(700, 400, "BOSS STAGE",
        GetColor(255, 0, 0));
}

void BossScene::End()
{
    m_Utyuu.End();
}