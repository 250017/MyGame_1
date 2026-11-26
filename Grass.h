#pragma once
#pragma once
#include "Engine/GameObject.h"
class Grass :
	public GameObject
{
public:
	Grass(GameObject* pParent);
	~Grass();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;
	void OnCollision(GameObject* pTarget) override;
	void SnapToGround(float height);
private:
	int hModel_;
	float GrassHeight_;
};

