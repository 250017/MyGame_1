#include "ObjectList.h"

vector<GameObject*> ObjectList::animals_;
vector<GameObject*> ObjectList::plants_;
vector<GameObject*> ObjectList::foods_;

void ObjectList::AddAnimal(GameObject* obj)
{
	if (obj != nullptr)
		animals_.push_back(obj);
}

void ObjectList::AddPlant(GameObject* obj)
{
	if (obj != nullptr)
		plants_.push_back(obj);
}

void ObjectList::AddFood(GameObject* obj)
{
	if (obj != nullptr)
		foods_.push_back(obj);
}

void ObjectList::RemoveObject(GameObject* obj)
{
	if (obj == nullptr) return;

	if (ObjectType::Animal == obj->GetType())
	{
		for (int i = 0; i < animals_.size(); i++) 
		{
			if (animals_[i] == obj) animals_.erase(animals_.begin() + i);
		}
	}
	if (ObjectType::Plant == obj->GetType())
	{
		for (int i = 0; i < plants_.size(); i++)
		{
			if (plants_[i] == obj) plants_.erase(plants_.begin() + i);
		}
	}
	if (ObjectType::Food == obj->GetType())
	{
		for (int i = 0; i < foods_.size(); i++)
		{
			if (foods_[i] == obj) foods_.erase(foods_.begin() + i);
		}
	}
}
