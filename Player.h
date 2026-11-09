#pragma once
#include "Engine/GameObject.h"


class Player : public GameObject
{
public:
	Player(GameObject* pParent);
	~Player();
	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;

	XMFLOAT3 GetPlayerPos() { return transform_.position_; }
private:
	int hModel_;
	Transform playerTransform;

	//視点移動関係
	XMFLOAT3 playerPos;
	XMFLOAT3 camPos;
	XMVECTOR vPos;
	XMVECTOR vCamPos;
	XMMATRIX matRot;
	XMMATRIX matCamRot;
	XMVECTOR vMove;
	XMVECTOR vCamMove;
	XMFLOAT3 camTarget;
	
	//マウスによるプレイヤーの視点操作
	void RotateByMouse();
};