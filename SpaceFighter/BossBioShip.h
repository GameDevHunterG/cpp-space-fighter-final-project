#pragma once
#include "Ship.h"
class BossBioShip : public Ship
{
public:
	BossBioShip();
	virtual ~BossBioShip() {}
	virtual void SetTexture(Texture* pTexture) { m_pTexture = pTexture; }
	virtual void Initialize(const Vector2 position, const double delaySeconds);
	virtual void Hit(const float damage);
	virtual void Draw(SpriteBatch& spriteBatch);
	virtual void Update(const GameTime& gameTime);
	virtual bool GetStage2() { return isNextStage; }
	virtual void loadcontent(ResourceManager& resourceManager);
	virtual CollisionType GetCollisionType() const { return (CollisionType::Enemy); }
private:
	virtual void NextStage();

	//variables
	bool isNextStage;
	Texture* m_pTexture;
	int m_s2attackcd = 8;
	int m_TimeAtLastAttack = 0;
	float m_FireRate = 0.5;
	float m_TimeAtLastShot = 0;
	float m_attackDuration = 4;
	double m_delaySeconds = 0;
};
