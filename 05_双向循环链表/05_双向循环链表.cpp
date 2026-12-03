#include<iostream>
using namespace std;

//定义双向循环链表的节点类型
struct Node
{
	Node(int data = 0)
		:data_(data)
		, next_(nullptr)
		, pre_(nullptr)
	{}

	int data_;//数据域
	Node* next_;//指向下一个节点
	Node* pre_;//指向前一个节点
};

//双向循环链表
class DoublyCircularLink
{
public:
	DoublyCircularLink()
	{
		head_ = new Node();
		head_->next_ = head_;
		head_->pre_ = head_;
	}
	~DoublyCircularLink()
	{
		Node* p = head_->next_;
		while (p != head_)
		{
			head_->next_ = p->next_;
			p->next_->pre_ = head_;
			delete p;
			p = head_->next_;//p重新指向第一个节点
		}
		delete head_;
		head_ = nullptr;
	}

public:
	//头插法 O(1)
	void InsertHead(int val)
	{
		Node* node = new Node(val);
		node->pre_ = head_;
		node->next_ = head_->next_;
		head_->next_->pre_ = node;
		head_->next_ = node;
	}

	//尾插法 O(1)
	void InsertTail(int val)
	{
		Node* node = new Node(val);

		node->next_ = head_;
		node->pre_ = head_->pre_;
		head_->pre_->next_ = node;
		head_->pre_ = node;
	}

	//删除第一个值相同的节点
	void Remove(int val)
	{
		Node* p = head_->next_;
		while (p != head_)
		{
			if (p->data_ == val)
			{
				//找到了
				p->next_->pre_ = p->pre_;
				p->pre_->next_ = p->next_;
				delete p;
				return;
			}
			else
			{
				p = p->next_;
			}
		}
	}

	//删除所有值相同的节点
	void RemoveAll(int val)
	{
		Node* p = head_->next_;
		while (p != head_)
		{
			if (p->data_ == val)
			{
				//找到了
				p->next_->pre_ = p->pre_;
				p->pre_->next_ = p->next_;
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
		while (p != head_)
		{
			if (p->data_ == val)
			{
				return true;
			}
			p = p->next_;
		}
		return false;
	}

	//打印
	void show()
	{
		Node* p = head_->next_;
		while (p != head_)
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
	DoublyCircularLink dcLink;

	dcLink.InsertTail(8);
	dcLink.InsertTail(18);
	dcLink.InsertTail(28);
	dcLink.InsertTail(38);
	dcLink.InsertTail(48);
	dcLink.InsertTail(58);
	dcLink.InsertTail(68);
	dcLink.InsertTail(78);
	dcLink.InsertTail(88);
	dcLink.InsertTail(98);
	dcLink.InsertTail(8);
	dcLink.InsertTail(8);
	dcLink.show();

	dcLink.InsertHead(100);
	dcLink.show();

	dcLink.Remove(12);
	dcLink.show();

	dcLink.RemoveAll(8);
	dcLink.show();

	dcLink.Find(88);
	dcLink.show();

}