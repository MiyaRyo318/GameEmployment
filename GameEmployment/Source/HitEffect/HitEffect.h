
#pragma once
#include "DxLib.h"
#include <vector>

class HitEffect
{
public:

    HitEffect();

    // エフェクト生成
    void Create(VECTOR position);

    // 更新
    void Update();

    // 描画
    void Draw();

    // 終了判定
    bool IsDead() const;

private:

    struct Particle
    {
        VECTOR position;
        VECTOR velocity;

        float radius;
        int life;
    };

    std::vector<Particle> m_Particles;

    bool m_Dead;
};
