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
	void InsertHead(int val)
	{
		Node* node = new Node(val);
		node->next_ = head_->next_;
		node->pre_ = head_;
		if (head_->next_ != nullptr)
		{
			head_->next_->pre_ = node;
		}
		head_->next_ = node;
	}

	//尾插法
	void InsertTail(int val)
	{
		Node* p = head_;
		while (p->next_ != nullptr)
		{
			p = p->next_;
		}

		//p->尾节点
		Node* node = new Node(val);
		node->pre_ = p;
		p->next_ = node;
	}

	//双向链表某个值相同节点删除
	void Remove(int val)
	{
		Node* p = head_->next_;

		while (p != nullptr)
		{
			if (p->data_ == val)
			{
				p->pre_->next_ = p->next_;
				if (p->next_ != nullptr)
				{
					p->next_->pre_ = p->pre_;
				}
				delete p;
				return;
			}
			else
			{
				p = p->next_;
			}
		}
	}

	//删除链表所有值相同的节点
	void RemoveAll(int val)
	{
		Node* p = head_;
		while (p != nullptr)
		{
			if (p->data_ == val)
			{
				p->pre_->next_ = p->next_;
				if (p->next_ != nullptr)
				{
					p->next_->pre_ = p->pre_;
				}
				Node* next = p->next_;
				delete p;
				p = next;
			}
			else
			{
				p = p->next_;
			}
		}
	}

	//节点搜索
	bool Find(int val)
	{
		Node* p = head_->next_;
		while (p != nullptr)
		{
			if (p->data_ == val)
			{
				return true;
			}
			else
			{
				p = p->next_;
			}
		}
		return false;
	}

	//链表节点输出函数
	void show()
	{
		Node* p = head_->next_;
		while (p != nullptr)
		{
			cout << p->data_ << " ";
			p = p->next_;
		}
		cout << endl;
	}
private:
	Node* head_;//指向头节点
};

int main()
{
	DoubleLink dLink;
	dLink.InsertTail(20);
	dLink.InsertTail(18);
	dLink.InsertTail(66);
	dLink.InsertTail(88);
	dLink.InsertTail(99);
	dLink.InsertTail(56);
	dLink.InsertTail(8);
	dLink.InsertTail(180);
	dLink.show();

	dLink.InsertHead(200);
	dLink.show();

	dLink.Remove(200);
	dLink.show();

	dLink.Remove(180);
	dLink.show();

	dLink.Remove(56);
	dLink.show();
}