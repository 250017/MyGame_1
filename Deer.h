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
    NodeStatus Flee();
    NodeStatus MoveToPlant();
    NodeStatus Eat();
    NodeStatus Idle();
    NodeStatus Wander();

private:
    XMFLOAT3 distinationPos_;

    //selector
    Selector* selector_ = new Selector();
    //sequence
    Sequence* sequence_ = new Sequence();

    //セレクターのルート
    Selector root_;
    //植物の発見とそこに向かう処理
    Sequence goToSequence_;
    //回復条件と食事処理
    Sequence eatSequence_;

    Meat* meat;

    bool isMoveToPlant;

};

