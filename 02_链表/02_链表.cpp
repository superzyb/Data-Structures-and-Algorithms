#include<iostream>
#include<cstdlib>
#include<ctime>
using namespace std;

//节点类型
struct Node //struct 方便外部访问数据 默认成员访问权限是public:
{
	Node(int data = 0) :data_(data), next_(nullptr) // 构造函数 定义一个链表节点，其中包括数据域和指针域 表示纯数据聚合体，默认成员访问权限为 public，适合无需封装的节点类型
	{
		//初始化在初始化列表中完成，函数体无需额外操作
	}
	int data_;//定义数据域 变量名为data_
	Node* next_;//定义指针域 变量名为next_
};

//单链表实现
class Clink //创建一个变量名为Clink的类或者对象
{
public://成员访问权限为公共
	Clink()//Clink的构造函数 初始化Clink类中的成员属性 创建哨兵头节点（不存储有效数据），head_ 指向该节点；初始时链表为空，tail_ 也指向哨兵头节点
	{
		// 给head_初始化指向头节点
		head_ = new Node(); //头节点 在堆区生成
		
		tail_ = head_;//尾节点
	}
	~Clink()//Clink的析构函数 释放Clink类中的成员占用的内存
	{
		//节点的释放
		Node* p = head_;//创建一个指针 p，使其指向头节点  p = head_ 将 head_ 中存储的地址值复制给了 p
		while (p != NULL)//while循环 判断条件是当指针 p 不为空时继续循环；当 p 为空时循环终止
		{
			head_ = head_->next_;//while循环的执行语句 头节点的地址域存储的下一个节点的地址
			delete p;//释放头节点的内存
			p = head_;//p 这个指针指向头节点的地址域存储的下一个节点的地址  p = head_ 将 head_ 中存储的地址值复制给了 p
		}
		head_ = NULL;//头节点置空 相当于头节点的地址域为空，头节点的地址域是一个空指针
		tail_ = NULL;//尾节点置空 相当于尾节点的地址域为空，尾节点的地址域是一个空指针
	}

public:

	

	//尾插法  O(n)
	void InsertTail(int val) //push_back 创建了一个成员函数，目的是对链表通过尾部插入数据 括号中是参数列表，表示使用该函数时需要传入一个int类型的值 也就是插入的新节点的数据域的值
	{
		//先找到当前链表的末尾节点
		Node* p = head_;//将头节点本身的地址 拷贝的指针p
		while (p->next_ != nullptr)//while循环 判断条件是 当 p 所指节点的 next_ 指针不为空时继续循环；当 next_ 为空时，说明 p 已指向当前链表最后一个节点，循环终止
		{
			p = p->next_;//p指针指向头节点中存储的下一个节点的地址
		}
		

		//生成新节点
		Node* node = new Node(val);//在堆区重新生成一个新节点 其中val表示传入新节点中数据域的值

		//把新节点挂在尾节点的后面
		p->next_ = node;//将新节点的地址存储到p这个指针所指向节点的地址域中 使该节点链接到新节点

		tail_ = node;//新插入的节点也就等于尾节点 此处未利用 tail_ 指针，仅为演示遍历查找尾节点的过程，实际工程中应直接使用 tail_ 实现 O(1) 插入
	}

	//链表的头插法  O(1)
	// 【设计决策】利用哨兵头节点(head_)简化插入逻辑，无需单独判断链表是否为空。
//   新节点始终插入在 head_ 之后、原首元节点之前，head_ 本身不存储有效数据。
	void InsertHead(int val) //push_front  
	{
		// 步骤1: 创建新节点（堆分配，val 初始化 data_）
		Node* node = new Node(val);

		// 步骤2: 链接新节点到原首元节点之前
	    // 关键顺序: 必须先保存原首元节点地址，再修改 head_->next_
	    // 若先执行 head_->next_ = node，则原首元节点地址丢失，链表断裂
		node->next_ = head_->next_;// 新节点的 next_ 指向原首元节点（可能为 nullptr）
		head_->next_ = node;// 哨兵头节点的 next_ 指向新节点

		// 步骤3: 维护尾指针 tail_
	//   触发条件: 仅当链表原本为空时（tail_ == head_），新节点才是第一个有效节点
	//   此时它既是首元节点也是尾节点，需更新 tail_
	//   若链表非空，尾节点不变，无需更新
		if (tail_ == head_)
		{
			tail_ = node;
		}
	}

	//链表节点的删除 值删除   O(n)
	//【设计决策】利用头节点和双指针p、q实现对链表的遍历
	//双指针是因为链表只能按照顺序向后遍历，无法回退
	// 【设计决策】利用哨兵头节点 + 双指针(p, q)实现值删除，O(n)
//   - 哨兵头节点使 q 始终有合法前驱，无需特判删除首元节点
//   - 双指针因链表单向不可回退，q 记录 p 的前驱以便修改链接
//   - 本实现仅删除第一个匹配节点；若需全删，应移除 return 并调整指针移动逻辑
	void Remove(int val)
	{
		//步骤一：创建两个指针p q 其中q指向头节点的地址，p指向下一个节点的地址
		Node* q = head_;
		Node* p = head_->next_;

		//步骤2：利用while循环遍历链表 利用if判断p指向节点的数据域是否和val相同
		while (p != nullptr) 
		{
			//步骤3：如果找到了对应的节点
			//关键顺序：必须先将这个节点的指针域更新到上一个节点的指针域，也就是q->next_=p->next_，然后再删除当前节点
			if (p->data_ == val)
			{
				//删除一个节点本身的操作是O(1)
				q->next_ = p->next_;
				//若被删节点是尾节点，需将 tail_ 回退至其前驱 q，防止尾指针悬垂
				if (p == tail_)
				{
					tail_ = q;
				}
				delete p;
				return;
			}
			//步骤4：如果没有找到就往下走
			//关键顺序：先将让q往后走一个，p再往后走
			else
			{
				q = p;
				p = p->next_;
			}
		}
	}

	//删除多个节点的值
	void RemoveAll(int val)
	{
		Node* q = head_;
		Node* p = head_->next_;

		while (p != NULL)
		{
			if (p->data_ == val)
			{
				q->next_ = p->next_;
				if (p == tail_)
				{
					tail_ = q;
				}
				delete p;
				//对指针p进行重置
				p = q->next_;
			}
			else
			{
				q = p;
				p = p->next_;
			}
		}
	}

	//单链表搜索  O(n)    数组的搜索  下标访问/随机访问 arr[i] O(1)   
	bool Find(int val)
	{
		Node* p = head_->next_;
		while (p != NULL)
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

	//链表打印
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
	Node* head_;//指向链表的头节点

	Node* tail_;//指向链表的尾节点

	friend void ReverseLink(Clink& link);

	friend bool GetlistKNode(Clink& link, int k, int& val);

	friend void MergeLink(Clink& link1, Clink& link2);

	friend bool IsLinkHasCircle(Clink& link, int& val);
};

//单链表逆序
void ReverseLink(Clink &link)
{
	Node* head = link.head_;
	Node* p = head->next_;
	if (p == NULL)
	{
		return;
	}
	head->next_ = NULL;
	while (p != NULL)
	{
		Node* q = p->next_;

		//p指针指向的节点进行头插
		p->next_ = head->next_;
		head->next_ = p;

		p = q;
	}
}

//求单链表倒数第k个节点的值
bool GetlistKNode(Clink& link,int k,int &val)
{
	Node* head = link.head_;
	Node* pre = head;
	Node* p = head;

	if (k < 1)
	{
		return false;
	}

	for (int i = 0; i < k ;i++)
	{
		p = p->next_;
		if (p == nullptr)
		{
			return false;
		}
	}

	//pre在头节点 p在正数第k个节点
	while (p != nullptr)
	{
		pre = pre->next_;
		p = p->next_;
	}
	val = pre->data_;
	return true;

}

//合并两个有序的单链表
void MergeLink(Clink& link1,Clink&link2)
{
	Node* p = link1.head_->next_;
	Node* q = link2.head_->next_;
	Node* last = link1.head_;
	link2.head_->next_ = nullptr;

	while (p != nullptr && q != nullptr)
	{
		if (p->data_ < q->data_)
		{
			last->next_ = p;
			p = p->next_;
			last = last->next_;
		}
		else
		{
			last->next_ = q;
			q = q->next_;
			last = last->next_;
		}
	}

	if (p != nullptr)
	{
		last->next_ = p;
	}
	else
	{
		last->next_ = q;
	}
}

//判断单链表是否存在环，存在返回环的入口节点
bool IsLinkHasCircle(Node *head, int& val)
{
	//定义两个快慢指针
	Node* fast = head;
	Node* slow = head;

	while (fast != nullptr&&fast->next_ != nullptr)
	{
		slow = slow->next_;
		fast = fast->next_->next_;
		if (slow == fast)
		{
			//快慢指针再次遇见，链表存在环
			fast = head;
			while (fast != slow)
			{
				slow = slow->next_;
				fast = fast->next_;
			}
			val = slow->data_;
			return true;
		}
	}
	return false;
}

//判断两个的单链表是否相交，如果相交，返回相交节点的值
bool IsLinkHasMerge(Node* head1, Node* head2, int& val)
{
	int cnt1 = 0;
	int cnt2 = 0;
	Node* p = head1;
	Node* q = head2;

	if (p == q)
	{
		return p->data_;
	}

	while (p != nullptr)
	{
		cnt1++;
		p = p->next_;
	}
	while (q != nullptr)
	{
		cnt2++;
		q = q->next_;
	}

	p = head1;
	q = head2;

	if (cnt1 > cnt2)
	{
		//第一个链表长
		int offset = cnt1 - cnt2;
		while (offset-- > 0)
		{
			p = p->next_;
		}
	}
	else
	{
		//第二个链表长
		int offset = cnt2 - cnt1;
		while (offset-- > 0)
		{
			q = q->next_;
		}
	}

	while (p != nullptr && q != nullptr)
	{
		if (p == q)
		{
			val = p->data_;
			return true;
		}
		p = p->next_;
		q = q->next_;

	}
	return false;

}



#if 0
int main()
{
	Node head1;
	Node n1(25), n2(67), n3(32), n4(18);
	head1.next_ = &n1;
	n1.next_ = &n2;
	n2.next_ = &n3;
	n3.next_ = &n4;
	

	Node head2;
	Node n5(31);
	head2.next_ = &n5;
	n5.next_ = &n2;
	
	int val;
	
	if (IsLinkHasMerge(&head1, &head2, val))
	{
		cout << "链表相交，相交的节点是：" << val << endl;
	}
}
#endif
#if 0
int main()
{
	Node head;
	Node n1(25), n2(67), n3(32), n4(18);
	head.next_ = &n1;
	n1.next_ = &n2;
	n2.next_ = &n3;
	n3.next_ = &n4;
	n4.next_ = &n2;
	int val;
	if (IsLinkHasCircle(&head, val))
	{
		cout << "链表存在环，环的入口节点是：" << val << endl;
	}

}
#endif



#if 0
int main()
{
	int arr[] = { 25,37,52,78,88,92,98,108 };
	int brr[] = { 13,23,40,56,62,77,109 };
	Clink link1;
	Clink link2;
	for (int v : arr)
	{
		link1.InsertTail(v);

	}
	for (int v : brr)
	{
		link2.InsertTail(v);

	}
	link1.show();
	link2.show();

	MergeLink(link1, link2);
	link1.show();
	link2.show();

}
#endif



#if 0
int main()
{
	Clink link;
	srand(time(0));
	for (int i = 0; i < 10; i++)
	{
		int val = rand() % 100;
		link.InsertTail(val);
	}
	link.show();
	ReverseLink(link);
	link.show();

	int kval;
	int k = 10;
	if (GetlistKNode(link, k, kval))
	{
		cout << "倒数第" << k << "个节点的值为：" << kval << endl;
	}
}

#endif


#if 0
int main()
{
	Clink link;
	srand(time(0));
	for (int i = 0; i < 10; i++)
	{
		int val = rand() % 100;
		link.InsertHead(val);
		cout << val << " ";
	}
	cout << endl;

	link.InsertTail(200);
	link.InsertHead(25);
	link.InsertHead(66);
	link.InsertHead(25);
	link.InsertHead(25);
	link.show();

	link.Remove(25);
	link.show();

	link.RemoveAll(25);
	link.show();
}
#endif