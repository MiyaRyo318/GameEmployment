#pragma once
#include "DxLib.h"

class Rasubosu
{
private:
    int m_Model;

    VECTOR m_Position;
    VECTOR m_Rotation;
    VECTOR m_Scale;

    // ìoèÍââèo
    VECTOR m_TargetPosition;
    bool m_IsEntering;
    float m_EnterSpeed;

public:
    Rasubosu();

    void Init();
    void Update();
    void Draw();
    void Release();
};
