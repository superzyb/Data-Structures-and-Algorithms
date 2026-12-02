#include<iostream>
#include<stdlib.h>
#include<ctime>
using namespace std;

struct Node
{
	Node(int data = 0) :data_(data), next(nullptr) {}
	int data_;
	Node* next;
};

//约瑟夫环问题 - 不带头节点的单向循环链表
void Joseph(Node* head,int k,int m)
{
	Node* p = head;
	Node* q = head;

	//将q指向最后一个
	while (q->next != head)
	{
		q = q->next;
	}

	//从第k个人开始报数
	for (int i = 1; i < k; i++)
	{
		q = p;
		p = p->next;
	}
	//p指针指向第k个人

	for (;;)
	{
		for (int i = 1; i < m; i++)
		{
			q = p;
			p = p->next;
		}

		//删除p指向的节点
		cout << p->data_ << " ";
		if (p == q)
		{
			delete p;
			break;
		}

		q->next = p->next;
		delete p;
		p = q->next;
	}
}

int main()
{
	Node* head = new Node(1);
	Node* n2 = new Node(2);
	Node* n3 = new Node(3);
	Node* n4 = new Node(4);
	Node* n5 = new Node(5);
	Node* n6 = new Node(6);
	Node* n7 = new Node(7);
	Node* n8 = new Node(8);

	head->next = n2;
	n2->next = n3;
	n3->next = n4;
	n4->next = n5;
	n5->next = n6;
	n6->next = n7;
	n7->next = n8;
	n8->next = head;

	Joseph(head, 1, 5);

}


#if 0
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

#endif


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
