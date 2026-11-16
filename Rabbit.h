#pragma once
#include "Enemy.h"
class Rabbit :
    public Enemy
{
public:
    Rabbit(GameObject* pParent);
    ~Rabbit();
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
    float RabbitHeight_;
    XMFLOAT3 distinationPos_;
    const XMVECTOR vFront = { 0, 0, 1, 0 };//前ベクトル

    bool IsArriveDistination;
    bool IsMove;

};

