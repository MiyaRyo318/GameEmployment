#include "BulletManager.h"
#include "DxLib.h"
#include <algorithm>
#include <cmath>

BulletManager::BulletManager()
{

}

void BulletManager::Init()
{
    m_Bullets.clear();

    m_HitEffects.clear();
}

void BulletManager::Update()
{
    for (auto& bullet : m_Bullets)
    {
        bullet.Update();
    }

    // 死んだ弾を削除
    m_Bullets.erase(std::remove_if(m_Bullets.begin(),m_Bullets.end(),[](const Bullet& bullet){return bullet.IsDead();}),m_Bullets.end());

    // 命中エフェクト更新
    for (auto& effect : m_HitEffects)
    {
        effect.Update();
    }

    // 終了したエフェクトを削除
    m_HitEffects.erase(
        std::remove_if(
            m_HitEffects.begin(),
            m_HitEffects.end(),
            [](const HitEffect& effect)
            {
                return effect.IsDead();
            }
        ),
        m_HitEffects.end()
    );
}

void BulletManager::Draw()
{
    for (auto& bullet : m_Bullets)
    {
        bullet.Draw();
    }

    // 命中エフェクト描画
    for (auto& effect : m_HitEffects)
    {
        effect.Draw();
    }
}

void BulletManager::End()
{
    m_Bullets.clear();
}

void BulletManager::ShootPlayerBullet(VECTOR position)
{
    Bullet bullet;

    // 敵のいる右方向へ発射
    VECTOR velocity = VGet(5.0f, 0.0f, 0.0f);

    bullet.Create(position, velocity, BULLET_PLAYER);

    m_Bullets.push_back(bullet);
}

void BulletManager::CheckEnemyCollision(Enemy& enemy)
{
    if (enemy.IsDead())
    {
        return;
    }

    VECTOR enemyPos = enemy.GetPosition();
    float enemyRadius = enemy.GetCollisionRadius();

    for (auto& bullet : m_Bullets)
    {
        // プレイヤー弾以外は無視
        if (bullet.GetOwner() != BULLET_PLAYER)
        {
            continue;
        }

        if (bullet.IsDead())
        {
            continue;
        }

        VECTOR bulletPos = bullet.GetPosition();

        float dx = bulletPos.x - enemyPos.x;
        float dy = bulletPos.y - enemyPos.y;
        float dz = bulletPos.z - enemyPos.z;

        float distance = sqrtf(dx * dx +dy * dy +dz * dz);

        float bulletRadius = 10.0f;

        if (distance <= enemyRadius + bulletRadius)
        {
            // 敵に10ダメージ
            enemy.Damage(10);

            // 命中位置にエフェクトを生成
            HitEffect effect;
            effect.Create(bulletPos);

            m_HitEffects.push_back(effect);

            // 弾を消す
            bullet.Destroy();
        }
    }
}

void BulletManager::ShootEnemyBullet(VECTOR position, int lane)
{
    Bullet bullet;

    // プレイヤーがいる左方向へ発射
    VECTOR velocity = VGet(-5.0f, 0.0f, 0.0f);

    bullet.Create(position, velocity, BULLET_ENEMY);

    m_Bullets.push_back(bullet);
}

void BulletManager::CheckPlayerCollision(Player& player)
{
    if (player.IsDead())
    {
        return;
    }

    VECTOR playerPos = player.GetPosition();

    float playerRadius = player.GetCollisionRadius();

    for (auto& bullet : m_Bullets)
    {
        // 敵弾以外は無視
        if (bullet.GetOwner() != BULLET_ENEMY)
        {
            continue;
        }

        if (bullet.IsDead())
        {
            continue;
        }

        VECTOR bulletPos = bullet.GetPosition();

        float dx = bulletPos.x - playerPos.x;

        float dy = bulletPos.y - playerPos.y;

        float dz = bulletPos.z - playerPos.z;

        float distance = sqrtf(dx * dx + dy * dy + dz * dz);

        float bulletRadius = 10.0f;

        if (distance <= playerRadius + bulletRadius)
        {
            // プレイヤーに10ダメージ
            player.Damage(10);

            // 命中位置に火花エフェクトを生成
            HitEffect effect;
            effect.Create(bulletPos);

            m_HitEffects.push_back(effect);

            // 弾を消す
            bullet.Destroy();
        }
    }
}

void BulletManager::CheckRasubosuCollision(Rasubosu& rasubosu)
{
    if (rasubosu.IsDead()) return;

    VECTOR bossPos = rasubosu.GetPosition();
    float bossRadius = rasubosu.GetCollisionRadius();

    for (auto& bullet : m_Bullets)
    {
        if (bullet.GetOwner() != BULLET_PLAYER || bullet.IsDead())
        {
            continue;
        }

        VECTOR bulletPos = bullet.GetPosition();

        float dx = bossPos.x - bulletPos.x;
        float dy = bossPos.y - bulletPos.y;
        float dz = bossPos.z - bulletPos.z;

        float distance = sqrtf(dx * dx + dy * dy + dz * dz);

        if (distance <= bossRadius + 10.0f)
        {
            rasubosu.Damage(10);

            HitEffect effect;
            effect.Create(bulletPos);
            m_HitEffects.push_back(effect);

            bullet.Destroy();
        }
    }
}