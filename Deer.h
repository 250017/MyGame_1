#pragma once
#include "Animal.h"

class Deer :
    public Animal
{
public:
    Deer(GameObject* pParent);
    ~Deer();
    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    void OnCollision(GameObject* target) override;

    NodeStatus Die();
    NodeStatus Flee();
    NodeStatus MoveToPlant();
    NodeStatus Eat();
    NodeStatus Idle();
    NodeStatus Wander();

    NodeStatus IsDead();
    NodeStatus IsHealthBelowHalf();
    NodeStatus HasFoundEnemy(GameObject* targetEnemy);
    NodeStatus HasFoundFood(GameObject* targetFood);
    NodeStatus IsTargetInEatRange(GameObject* targetFood);

private:
    XMFLOAT3 distinationPos_;

    //selector
    Selector* selector_ = new Selector();
    //sequence
    Sequence* sequence_ = new Sequence();

    //セレクターのルート
    Selector root_;
    //死亡処理
    Sequence deathSequence_;
    //敵の発見と逃走処理
    Sequence fleeSequence_;
    //植物の発見とそこに向かう処理
    Sequence goToSequence_;
    //回復条件と食事処理
    Sequence eatSequence_;


    //見つけたターゲット
    GameObject* targetEnemy_;
    GameObject* targetFood_;

    Meat* meat;

    bool isMoveToPlant;

    const int IdleTime = 900;
    const int WalkingTime = 300;
    const int EatTime = 900;

    //行動を決定する時に目安の格率
	const int EatRate = 15;
	const int WanderRate = 5;
	const int IdleRate = 80;
};

