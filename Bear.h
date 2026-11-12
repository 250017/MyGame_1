#pragma once
#include "Enemy.h"
class Bear :
    public Enemy
{
public:
    Bear(GameObject* pParent);
    ~Bear();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
	void OnCollision(GameObject* pTarget) override;
private:
	void DecideDistinationPos();
    int hModel_;
    int timer_;
    float moveSpeed_;
    float bearHeight_;
	XMFLOAT3 distinationPos_;
    const XMVECTOR vFront = { 0, 0, 1, 0 };//前ベクトル

    bool IsArriveDistination;
	bool IsMove;
    
};

