#pragma once
#include "Engine/GameObject.h"
class Meat :
	public GameObject
{
public:
	Meat(GameObject* pParent);
	~Meat();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
	void OnCollision(GameObject* pTarget) override;
private:
	int hModel_;
	float MeatHeight_;
};

