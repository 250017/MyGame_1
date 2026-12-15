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
    AnimalSettings GetSettings();

    //行動
    NodeStatus Attack();
    NodeStatus MoveToPlant();
    NodeStatus Eat();
    NodeStatus Idle();
    NodeStatus Wander();

    //条件
    NodeStatus CanAttackEnemy() override;
    NodeStatus CanChaseEnemy() override;
    NodeStatus CanFlee() override;

private:
    XMFLOAT3 distinationPos_;

    //selector
    Selector* selector_ = new Selector();
    //sequence
    Sequence* sequence_ = new Sequence();

    //セレクターのルート
    Selector root_;
    //攻撃処理
    Sequence attackSequence_;
    //敵を追う処理
    Sequence chaseEnemySequence_;
    //植物の発見とそこに向かう処理
    Sequence chasePlantSequence_;
    //回復条件と食事処理
    Sequence eatSequence_;

    Meat* meat;

   
};

