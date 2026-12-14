#pragma once

#include "../Camera/Camera.h"
#include "../Utyuu/Utyuu.h"

class BossScene
{
public:

    void Init();
    void Update();
    void Draw();
    void End();

private:

    Camera m_Camera;
    Utyuu m_Utyuu;
};