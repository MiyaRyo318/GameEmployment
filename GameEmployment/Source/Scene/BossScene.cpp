#include "BossScene.h"
#include "DxLib.h"

void BossScene::Init()
{
}

void BossScene::Update()
{
}

void BossScene::Draw()
{
    // 仮のボスステージ画面
    DrawBox(0, 0, 1600, 900,GetColor(30, 10, 10),TRUE);

    DrawString(700, 400,"BOSS STAGE",GetColor(255, 0, 0));
}

void BossScene::End()
{
}
