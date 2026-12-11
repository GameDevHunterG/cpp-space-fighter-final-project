#pragma once
#include "Weapon.h"
#include "BossProjectile.h"
class BossBlaster : public Weapon
{
public:
	BossBlaster(const std::string &key) : Weapon(key, false, true, TriggerType::Primary) {  }
	virtual ~BossBlaster() {  }

	virtual void SetProjectilePool(std::vector<BossProjectile*>* pProjectiles) { m_pProjectiles = pProjectiles; }

	virtual void Fire(TriggerType triggerType);

	virtual bool CanFire() const { return m_cooldown <= 0; }

	virtual void SetCooldownSeconds(const float seconds) { m_cooldownSeconds = seconds; }

	virtual void Update(GameTime& gameTime);

	virtual BossProjectile *GetBossProjectile();

private:
	std::vector<BossProjectile*>* m_pProjectiles = nullptr;
	float m_cooldown = 0;
	float m_cooldownSeconds = 0.35;
};

