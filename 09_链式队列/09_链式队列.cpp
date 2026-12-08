#include<iostream>
using namespace std;

//链式队列
class LinkQueue
{
public:
	LinkQueue()
	{
		head_ = new Node();
		head_->next_ = head_;
		head_->pre_ = head_;
		size_ = 0;
	}
	~LinkQueue()
	{
		Node* p = head_->next_;
		while (p != head_)
		{
			head_->next_ = p->next_;
			p->next_->pre_ = head_;
			delete p;
			p = head_->next_;
		}
		delete head_;
		head_ = nullptr;
	}

public:
	//入队
	void push(int val)
	{
		Node* node = new Node(val);
		node->next_ = head_;
		node->pre_ = head_->pre_;
		head_->pre_->next_ = node;
		head_->pre_ = node;
		size_++;
	}

	//出队
	void pop()
	{
		/*if (head_->next_ == head_)
			throw "LinkQueue is empty!";*/
		Node* p = head_->next_;
		head_->next_ = p->next_;
		p->next_->pre_ = head_;
		delete p;
		size_--;
	}

	//获取对头元素
	int front()const
	{
		if (head_->next_ == head_)
			throw "LinkQueue is empty!";
		return head_->next_->data_;
	}

	//获取对尾元素
	int back()const
	{
		if (head_->pre_ == head_)
			throw "LinkQueue is empty!";
		return head_->pre_->data_;
	}

	//判空
	bool empty()const
	{
		return head_->next_ == head_;
	}

	//返回链表的节点个数  遍历整个链表
	int size()const
	{
		int size = 0;
		if (head_->next_ == head_)
			return size
			;
		Node* p = head_->next_;
		while (p != head_)
		{
			p = p->next_;
			size++;
		}
		return size;
	}

	//返回链表的节点个数 直接添加成员变量
	int size1()const
	{
		return size_;
	}

private:
	struct Node
	{
		Node(int data = 0) :
			data_(data)
			, next_(nullptr)
			, pre_(nullptr)
		{}
		int data_;//数据域
		Node* next_;//指向下一个节点的指针域
		Node* pre_;//指向前一个节点的指针域
	};
	Node* head_;//指向头节点
	int size_;//记录链表的节点个数
};



int main()
{
	int arr[] = { 12,4,56,7,89,31,53,75 };
	LinkQueue que;

	for (int v : arr)
	{
		que.push(v);
	}

	cout << que.front() << endl;
	cout << que.back() << endl;
	cout << que.size() << endl;
	cout << que.size1() << endl;
	cout << endl;

	que.push(100);
	que.push(200);
	que.push(300);
	cout << que.front() << endl;
	cout << que.back() << endl;
	cout << que.size() << endl;
	cout << que.size1() << endl;
	cout << endl;


	while (!que.empty())
	{
		cout << que.front() << " " << que.back() << " " << endl;
		que.pop();
	}
	cout << que.size() << endl;
	cout << que.size1() << endl;
	cout << endl;
}