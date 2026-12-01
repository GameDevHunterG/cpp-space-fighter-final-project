#pragma once
#include "Weapon.h"
#include "BossProjectile.h"
class BossBlaster : public Weapon
{
public:
	BossBlaster(const std::string &key) : Weapon(key, false, true, TriggerType::None) {  }
	virtual ~BossBlaster() {  }

	virtual void SetProjectilePool(std::vector<BossProjectile*>* pProjectiles) { m_pProjectiles = pProjectiles; }

private:
	std::vector<BossProjectile*>* m_pProjectiles = nullptr;
};

