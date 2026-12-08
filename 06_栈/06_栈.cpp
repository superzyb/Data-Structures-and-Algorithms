#include<iostream>
#include<algorithm>
using namespace std;

//顺序栈 C++容器适配器 stack  push pop  top  empty  size
class SeqStack
{
public:
	SeqStack(int size = 10)
		:mtop(0)
		, mcap(size)
	{
		mpStack = new int[mcap];
	}
	~SeqStack()
	{
		delete[]mpStack;
		mpStack = nullptr;
	}
public:
	//入栈
	void push(int val)
	{
		if (mtop == mcap)
		{
			//栈扩容
			expand(2 * mcap);
		}
		mpStack[mtop++] = val;
	}

	//出栈
	void pop()
	{
		if (mtop == 0)
		{
			throw "stack is empty!";
		}
		mtop--;
	}

	//获取栈顶元素
	int top()const
	{
		if (mtop == 0)
		{
			throw "stack is empty!";
		}
		return mpStack[mtop - 1];
	}

	//判断栈空
	bool empty()const
	{
		return mtop == 0;
	}

	//栈元素个数
	int size()const
	{
		return mtop;
	}


private:
	void expand(int size)
	{
		int* p = new int[size];
		//memcpy(p, mpStack, mtop*sizeof(int));
		copy(mpStack, mpStack+mtop, p);
		delete[]mpStack;
		mpStack = p;
		mcap = size;
	}
private:
	int* mpStack;
	int mtop;   //表示栈顶位置
	int mcap;   //栈空间大小
};


int main()
{
	int arr[] = { 12,4,56,7,89,31,53,75 };
	SeqStack s;

	for (int v : arr)
	{
		s.push(v);
	}

	while (!s.empty())
	{
		cout << s.top() << " ";
		s.pop();
	}
	cout << endl;
}