#include<iostream>
using namespace std;

//定义双向链表的节点类型
struct Node
{
	Node(int data =0 )
		:data_(data)
		,next_(nullptr)
		,pre_(nullptr)
	{}
	int data_;//数据域
	Node* pre_;//指向前一个节点
	Node* next_;//指向下一个节点
};

//双向链表
class DoubleLink
{
public:
	DoubleLink()
	{
		head_ = new Node();
	}
	~DoubleLink()
	{
		Node* p = head_;
		while (p != nullptr)
		{
			head_ = head_->next_;
			delete p;
			p = head_;
		}
	}
public:
	//头插法
private:
	Node* head_;//指向头节点
};

int main()
{

}