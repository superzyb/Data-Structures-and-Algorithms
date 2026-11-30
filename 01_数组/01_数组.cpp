// 01_数组.cpp

#include<iostream>
#include<stdlib.h>
#include<time.h>
#include<string.h>
using namespace std;



//整形数组，把偶数调整的数组的左边，奇数调整到数组的右边
void AdjustArray(int arr[], int size) //时间复杂度O(n)
{
	int* p = arr;
	int* q = arr + size - 1;
	while (p < q)
	{
		while (p < q)
		{
			//p从左向右找奇数
			if ((*p & 0x1) == 1)
			{
				break;
			}
			p++;
		}
		
		while (p < q)
		{
			//q从右往左找偶数
			if ((*q & 0x1) == 0)
			{
				break;
			}
			q--;
		}

		//p 指向 奇数
		//q 指向 偶数
		if (p < q)
		{
			int tmp = *p;
			*p = *q;
			*q = tmp;
			p++;
			q--;
		}
	}
}

void AdjustArray2(int arr2[], int size2)
{
	int* p2 = arr2;
	int* q2 = arr2 + size2 - 1;

	while (p2 < q2)
	{
		//p从左向右找奇数
		if ((*p2 % 2) == 0)
		{
			p2++;
			continue;
		}

		//q从右向左找偶数
		if ((*q2 % 2) != 0)
		{
			q2--;
			continue;
		}

		int tmp = *p2;
		*p2 = *q2;
		*q2 = tmp;
		p2++;
		q2--;
	}
}

int main()
{
	int arr[10] = { 0 };
	srand(time(0));
	for (int i = 0; i < 10; i++)
	{
		arr[i] = rand() % 100;
	}
	for (int v : arr)
	{
		cout << v << " ";
	}
	cout << endl;

	AdjustArray(arr, 10);
	
	for (int v : arr)
	{
		cout << v << " ";
	}
	cout << endl;
	cout << endl;
	
	int arr2[10] = { 0 };
	srand(time(0));
	for (int i = 0; i < 10; i++)
	{
		arr2[i] = rand() % 100;
	}
	for (int v : arr2)
	{
		cout << v << " ";
	}
	cout << endl;

	AdjustArray2(arr2, 10);

	for (int v : arr2)
	{
		cout << v << " ";
	}
	cout << endl;
}




#if 0
//逆序字符串
void Reverse(char arr[], int size)
{
	char* p = arr;
	char* q = arr + size - 1;
	while (p < q)
	{
		char ch = *p;
		*p = *q;
		*q = ch;
		p++;
		q--;
	}
}

int main()
{
	char arr[] = "hello world";
	Reverse(arr, strlen(arr));
	cout << arr << endl;
}
#endif


#if 0
//数组实现
class Array
{
public:
	Array(int size = 10) :mCur(0), mCap(size)
	{
		mpArr = new int[mCap]();
	}
	~Array()
	{
		delete[]mpArr;
		mpArr = nullptr;
	}

public:
	//末尾增加元素
	void push_back(int val)
	{
		if (mCur == mCap)
		{
			expand(2 * mCap);
		}
		mpArr[mCur] = val;
		mCur++;
	}
	//末尾删除元素
	void pop_back()
	{
		if (mCur == 0)
		{
			return;
		}
		mCur--;
	}
	//按位置增加元素
	void insert(int pos, int val)
	{
		if (pos < 0 || pos > mCur)
		{
			return;
		}

		if (mCur == mCap)
		{
			expand(2 * mCap); //O(n)
		}

		//移动元素
		for (int i = mCur - 1; i >= pos; i--)
		{
			mpArr[i + 1] = mpArr[i];
		}

		mpArr[pos] = val;
		mCur++;
	}
	//按元素的位置删除
	void erase(int pos)
	{
		if (pos < 0 || pos >= mCur)
		{
			return;
		}

		for (int i = pos + 1; i < mCur; i++)
		{
			mpArr[i - 1] = mpArr[i];
		}

		mCur--;
	}
	//元素查询
	int find(int val)
	{
		for (int i = 0; i < mCur; i++)
		{
			if (mpArr[i] == val)
			{
				return i;
			}
		}
		return -1;
	}

	//打印数据的接口
	void show()const
	{
		for (int i = 0; i < mCur; i++)
		{
			cout << mpArr[i] << " ";
		}
		cout << endl;
	}

private:
	//内部数组扩容接口
	void expand(int size)
	{
		int* p = new int[size];
		memcpy(p, mpArr, sizeof(int) * mCap);
		delete[]mpArr;

		mpArr = p;
		mCap = size;
	}
private:
	int* mpArr;   //指向可扩容的数组内存
	int mCap;    //数组的容量
	int mCur;     //数组有效元素个数
};

int main()
{
	Array arr;

	srand(time(0));

	for (int i = 0; i < 10; i++)
	{
		arr.push_back(rand() % 100);
	}

	arr.show();
	arr.pop_back();
	arr.show();

	arr.insert(0, 100);
	arr.show();

	arr.insert(10, 200);
	arr.show();

	int pos = arr.find(100);
	if (pos != -1)
	{
		arr.erase(pos);
		arr.show();
	}
	
}
#endif