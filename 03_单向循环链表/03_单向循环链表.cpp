#include<iostream>
#include<stdlib.h>
#include<ctime>
using namespace std;

//单向循环链表
class CircleLink
{
public:

	CircleLink()
	{
		head_ = new Node();
		tail_ = head_;
		head_->next = head_;
	}
	~CircleLink()
	{
		Node* p = head_->next;
		while (p != head_)
		{
			head_->next = p->next;
			delete p;
			p = head_->next;
		}
		delete head_;
	}

public:
	//尾插法
	void InsertTail(int val)
	{
		Node* node = new Node(val);
		node->next = tail_->next;
		tail_->next = node;
		tail_ = node;//更新tail_指针指向新的尾节点
	}

	//头插法
	void InsertHead(int val)
	{
		Node* node = new Node(val);
		node->next = head_->next;
		head_->next = node;
		if (node->next == head_)
		{
			tail_ = node;
		}

	}

	//删除节点
	void Remove(int val)
	{
		Node* q = head_;
		Node* p = head_->next;
		while (p != head_)
		{
			if (p->data_ == val)
			{
				//找到删除节点
				q->next = p->next;
				if (q->next == head_)
				{
					tail_ = q;
				}
				delete p;
				return;
			}
			else
			{
				q = q->next;
				p = p->next;
			}
		}
	}

	//删除值相同的所有节点
	void RemoveAll(int val)
	{
		Node* q = head_;
		Node* p = head_->next;

		while (p != head_)
		{
			if (p->data_ == val)
			{
				q->next = p->next;
				if (p == tail_)
				{
					tail_ = q;
				}
				delete p;
				p = q->next;
			}
			else
			{
				q = p;
				p = p->next;
			}
		}
	}

	//查询
	bool Find(int val) const
	{
		Node* p = head_->next;
		while (p != head_)
		{
			if (p->data_ == val)
			{
				return true;
			}
		}
		return false;
	}

	//打印链表
	void Show()const
	{
		Node* p = head_->next;
		while (p != head_)
		{
			cout << p->data_ << " ";
			p = p->next;
		}
		cout << endl;
	}

private:
	struct Node
	{
		Node(int data = 0):data_(data),next(nullptr){}
		int data_;
		Node* next;
	};

	Node* head_;//指向头节点
	Node* tail_;//指向尾节点
};


int main()
{
	CircleLink cLink;

	cLink.InsertTail(3);
	cLink.InsertTail(45);
	cLink.InsertTail(3);
	cLink.InsertTail(34);
	cLink.InsertTail(72);
	cLink.InsertTail(6);
	cLink.InsertTail(9);
	cLink.InsertTail(3);
	cLink.InsertTail(4);
	cLink.Show();

	cLink.RemoveAll(3);
	cLink.Show();
}



#if 0
int main()
{
	CircleLink cLink;
	srand(time(NULL));

	cLink.InsertHead(100);

	for (int i = 0; i < 10; i++)
	{
		cLink.InsertTail(rand() % 100);
	}
	cLink.InsertTail(200);
	cLink.Show();

	cLink.Remove(200);
	cLink.Show();

	cLink.InsertTail(300);
	cLink.Show();

}

#endif
