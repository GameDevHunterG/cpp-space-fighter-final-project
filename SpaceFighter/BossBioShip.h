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
	virtual CollisionType GetCollisionType() const { return CollisionType::Enemy | CollisionType::Ship; }
private:
	virtual void NextStage();

	//variables
	bool isNextStage;
	Texture* m_pTexture;
	float m_delaySeconds = 0;
	
	//cooldown data
	float cd_s_attackDur = 6;
	float cd_attackDur = 0;
	float cd_s_attack = 4;
	float cd_attack = 0;
	float cd_s_fire = 0.25;
	float cd_fire = 0;

	// boss movement controls
	float m_w = 4; //half-width
	float m_h = 1.5; //peak height
	float m_T = 6; //length of trip
};
