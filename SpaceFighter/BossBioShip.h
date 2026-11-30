#pragma once
#include "Ship.h"
class BossBioShip : Ship
{
public:
	BossBioShip();
	virtual ~BossBioShip() {}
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
};

