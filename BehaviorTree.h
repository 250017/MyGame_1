#pragma once
#include <functional>
#include <vector>
#include <iostream>

using namespace std;




enum NodeStatus
{
	Success,
	Failure,
	Runnning
};

class BTNode
{
	public :
		virtual NodeStatus UpdateNode() = 0;
		virtual ~BTNode();
};

class Sequence : public BTNode
{
public:
	NodeStatus UpdateNode() override
	{
		for (int i = 0; i < children_.size(); i++)
		{
			auto&child = children_[i];
			NodeStatus status = child();
			if (status != NodeStatus::Success) return status;
		}
		return NodeStatus::Success;
	}
	void AddChild(function<NodeStatus()> child)
	{
		children_.push_back(child);
	}
private:
	vector <function<NodeStatus()>> children_;
	
};

class Selector : public BTNode
{
public:
	NodeStatus UpdateNode() override
	{
		for (int i = 0; i < children_.size(); i++)
		{
			auto& child = children_[i];
			NodeStatus status = child();
			if (status != NodeStatus::Failure) return status;
		}
		return NodeStatus::Failure;
	}
	void AddChild(function<NodeStatus()> child)
	{
		children_.push_back(child);
	}

private:
	vector <function<NodeStatus()>> children_;
};