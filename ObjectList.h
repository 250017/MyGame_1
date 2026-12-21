#pragma once
#include "Engine/GameObject.h"
#include <vector>

using namespace std;


//ゲームオブジェクトをリストにまとめて持っておくクラス
class ObjectList
{
public:

	//リストを渡す
	static vector<GameObject*> GetAnimals() { return animals_; }
	static vector<GameObject*> GetPlants() { return plants_; }
	static vector<GameObject*> GetFoods() { return foods_; }


	//リストにまだ登録されているか
	static bool ContainsObject(GameObject* obj);

	//種類に分けて追加
	static void AddList(GameObject* obj);

	static void RemoveObject(GameObject* obj);

private:
	static vector<GameObject*> animals_;
	static vector<GameObject*> plants_;
	static vector<GameObject*> foods_;
};


