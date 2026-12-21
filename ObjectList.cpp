#include "ObjectList.h"

vector<GameObject*> ObjectList::animals_;
vector<GameObject*> ObjectList::plants_;
vector<GameObject*> ObjectList::foods_;

bool ObjectList::ContainsObject(GameObject* obj)
{
	if (obj == nullptr) return false;

	if (ObjectType::Animal == obj->GetType())
	{
		for (int i = 0; i < animals_.size(); i++)
		{
			if (animals_[i] == obj) return true;
		}
	}
	if (ObjectType::Plant == obj->GetType())
	{
		for (int i = 0; i < plants_.size(); i++)
		{
			if (plants_[i] == obj) return true;
		}
	}
	if (ObjectType::Food == obj->GetType())
	{
		for (int i = 0; i < foods_.size(); i++)
		{
			if (foods_[i] == obj) return true;
		}
	}
	return false;
}

void ObjectList::AddList(GameObject* obj)
{
	if (obj == nullptr) return;

	if (ObjectType::Animal == obj->GetType())
	{
		animals_.push_back(obj);
	}
	if (ObjectType::Plant == obj->GetType())
	{
		plants_.push_back(obj);
	}
	if (ObjectType::Food == obj->GetType())
	{
		foods_.push_back(obj);
	}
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
