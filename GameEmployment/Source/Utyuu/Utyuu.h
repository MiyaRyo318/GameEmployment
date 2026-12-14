#pragma once
#include "DxLib.h"

class Utyuu
{
private:

    int m_Model;

    VECTOR m_Position;
    VECTOR m_Rotation;
    VECTOR m_Scale;

public:

    Utyuu();

    void Init();

    void Update();

    void Draw();

    void End();
};