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
	bool IsFindPlayer();
protected:
	void Move(XMFLOAT3 distinationPos, float moveSpeed);
	void SnapToGround(float height);
private:
	const XMVECTOR vFront = { 0, 0, 1, 0 };//前ベクトル

	bool IsArriveDistination;
	bool IsMove;

};