

#include "Level01.h"
#include "BioEnemyShip.h"
#include "BossBioShip.h"
#include "BossBlaster.h"


void Level01::LoadContent(ResourceManager& resourceManager)
{
	// Setup enemy ships
	Texture *pTexture = resourceManager.Load<Texture>("Textures\\BioEnemyShip.png");

	const int COUNT = 21;

	double xPositions[COUNT] =
	{
		0.25, 0.2, 0.3,
		0.75, 0.8, 0.7,
		0.3, 0.25, 0.35, 0.2, 0.4,
		0.7, 0.75, 0.65, 0.8, 0.6,
		0.5, 0.4, 0.6, 0.45, 0.55
	};
	
	double delays[COUNT] =
	{
		0.0, 0.25, 0.25,
		3.0, 0.25, 0.25,
		3.25, 0.25, 0.25, 0.25, 0.25,
		3.25, 0.25, 0.25, 0.25, 0.25,
		3.5, 0.3, 0.3, 0.3, 0.3
	};

	float delay = 3.0; // start delay
	Vector2 position;

	for (int i = 0; i < COUNT; i++)
	{
		delay += delays[i];
		position.Set(xPositions[i] * Game::GetScreenWidth(), -pTexture->GetCenter().Y);

		BioEnemyShip *pEnemy = new BioEnemyShip();
		pEnemy->SetTexture(pTexture);
		pEnemy->SetCurrentLevel(this);
		pEnemy->Initialize(position, (float)delay);
		AddGameObject(pEnemy);
	}

	// Setup Boss ship
	float bossDelay = 3.75;
	double bossPosition = 0.5;
	Texture* pBossTexture = resourceManager.Load<Texture>("Textures\\BioEnemyBoss.png");

	delay += bossDelay;
	position.Set(bossPosition * Game::GetScreenWidth(), -pBossTexture->GetCenter().Y);

	BossBioShip* pBoss = new BossBioShip();
	pBoss->SetTexture(pBossTexture);
	pBoss->SetCurrentLevel(this);

	// setup boss weapon
	BossBlaster* pBossBlaster = new BossBlaster("Main Blaster");
	Texture* pBossProjectile = resourceManager.Load<Texture>("Textures\\BossBullet.png");
	std::vector<BossProjectile*>* pBossProjectiles = new std::vector<BossProjectile*>;
	for (int i = 0; i < 100; i++)
	{
		BossProjectile* pProjectile = new BossProjectile();
		pBossProjectiles->push_back(pProjectile);
		AddGameObject(pProjectile);
	}
	pBossBlaster->SetProjectilePool(pBossProjectiles);

	BossProjectile::SetBossTexture(pBossProjectile);
	pBoss->AttachItem(pBossBlaster, Vector2::UNIT_Y * -20);
	pBoss->Initialize(position, (float)delay);
	AddGameObject(pBoss);

	// Setup background
	SetBackground(resourceManager.Load<Texture>("Textures\\SpaceBackground01.png"));

	Level::LoadContent(resourceManager);
}

