#pragma once

#include "Engine/GameObject.h"
#include "Player.h"
#include <string>
#include <vector>
#include "Meat.h"
#include "BehaviorTree.h"

struct AnimalSettings
{
    float Height; //高さ
    float AttackPower; //攻撃力
    float StartHp; //基準のHP
    float FleeTime; //逃げる時間
    float IdleTime; //待機時間
    float WalkingTime; //歩き回る時間
    float EatTime; //食べ終わるまでにかかる時間
    float AttackTime; //攻撃時間
    float HalfViewAngle; //視野角の半分
    float ViewDistance; //見える距離
    float AttackDistance; //攻撃できる距離
    float EatDistance; //食べられる距離
    float ChaceEnemySpeedMultiplier; //敵を追いかけるときのスピード
    float FleeSpeedMultiplier; //逃げるときのスピード通常の何倍か

    //行動選択の時の目安確率
    float EatRate;
    float WanderRate;
    float IdleRate;

    //動物共通の処理のためのアニメーション
    int AnimDeath;
    int AnimDash;
    int AnimAttack;
};

enum State
{
    Idle,
    Wnader,
    Chase,
    Attack,
    Flee,
    Eat,
    Dead
};

class Animal : public GameObject
{
public:
    Animal(GameObject* parent, const std::string& name, ObjectType type,
        AnimalSettings settings);
    ~Animal();

    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    void OnCollision(GameObject* target);

    bool IsFindTarget(GameObject* target);
    bool IsTargetNearby(GameObject* target);
    void AllowDeletion();//消せるようにする

protected:
    void DecideDirection(GameObject* target); //目的のオブジェクトへの方向を決定
    void DecideEscapeDirection(GameObject* target);
    void DecideRandomDirection(); //ランダムに方向を設定
    void Move(float moveSpeed);
    void SnapToGround(float height);
    void TakeDamageFrom(GameObject* attacker) override;
    void ChangeState(State state);
    void SetAnimation(int animationNum);
    float GetAttackPower() override; //攻撃力をもらう


    //自分自身から対象までの距離の2条を取得する関数
    float GetDistance(GameObject* target); 

    void ResetActionState();


    //受け取ったリストを調査して視界に入っている一番距離が近いオブジェクトのポインタを返す。boolはプレイヤーを判定対象に含めるかどうか
    GameObject* FindNearestVisibleTarget(std::vector<GameObject*> objectList, bool includePlayer);

    //受け取ったリストの一番距離が近いオブジェクトのポインタを返す
    //敵から攻撃を受けた時に使う
    GameObject* NearestTarget(std::vector<GameObject*> objectList);

    //ビヘイビアツリー関連
    NodeStatus Die();
    NodeStatus Flee();
    NodeStatus Attack();
    NodeStatus MoveToTarget(GameObject* target); //対象まで移動する関数

    NodeStatus IsDead();
    //行動条件
    virtual NodeStatus CanAttackEnemy() = 0;
    virtual NodeStatus CanChaseEnemy() = 0;
    virtual NodeStatus CanFlee() = 0;

    NodeStatus IsHealthBelowHalf();
    NodeStatus HasFoundEnemy(GameObject* targetEnemy);
    NodeStatus HasFoundFood(GameObject* targetFood);
    NodeStatus IsTargetInAttackRange(GameObject* targetEnemy);
    NodeStatus IsTargetInEatRange(GameObject* targetFood);
protected:
    //各オブジェクトで初期化する変数・定数
    int hModel_;

    float hp_; //現在のHP
    
    float moveSpeed_;

    float fleeTimer_; //逃げている時間

    bool takeDamage_;

    bool isWiting_; //待機中か
    bool isWalking_; //徘徊中か
    bool isEating_;
    bool isFleeing_; //逃げているかどうか
    bool isActionFinished_; //行動が終了したか

    bool isMoveToTarget_;
    bool isMoveToFood_;
    bool isMoveToEnemy_;

    //見つけたターゲット
    GameObject* targetEnemy_;
    GameObject* targetFood_;

    bool isMoving_;

    bool hasPendingHitFromPlayer_;
    bool hasPendingHitFromAnimal_;


    float attackTimer_;
    float eatTimer_;
    int idleTimer_;
    int walkingTimer_;

    int animationNum_; //再生するアニメーション
    int oldAnimationNum_;
	int animationStartFrame_; //アニメーションのフレーム数

   
    int actionRoll_; //行動決定乱数



    //Animalで初期化する変数・定数
    State state_;

    const int MapWidth = 1000;
    const int MapDepth = 1000;
    const XMVECTOR Front = { 0, 0, 1, 0 };//前ベクトル
    const float StartY = 10.0f;

    const AnimalSettings Setting;

    float timer_;

    Player* player_;

    bool isDeathAnimationPlaying_;
    bool isDead_; //死んでいるか
    bool isAttack_; //攻撃中か
    bool canDelete_; //消せるか

    bool hasDecidedDirection_; //進む方向が決まっているか

    bool hasArrivedAtTarget_;

    Meat* meat_;

    //ビヘイビアツリー関連
    Sequence deathSequence_;
    Sequence fleeSequence_;
    Sequence attackSequence_;
    //敵を追う処理
    Sequence chaseEnemySequence_;
};