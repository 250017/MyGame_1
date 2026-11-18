#pragma once
#include "Engine/GameObject.h"
class Mushroom :
    public GameObject
{
public:
	Mushroom(GameObject* pParent);
	~Mushroom();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
	void OnCollision(GameObject* pTarget) override;
private:
	int hModel_;
	float MushroomHeight_;
};

