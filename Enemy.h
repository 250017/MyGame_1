#pragma once
#pragma once
#include "Engine/GameObject.h"


class Enemy : public GameObject
{
public:
	Enemy(GameObject* pParent);
	~Enemy();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
	void OnCollision(GameObject* pTarget) override;
private:
	int hModel_;
	Transform enemyTransform;


};