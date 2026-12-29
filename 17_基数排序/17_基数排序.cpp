#include<iostream>
#include<stdlib.h>
#include<time.h>
#include<string>
#include<vector>
using namespace std;

//基数排序
/*
基数排序核心代码
mod = 10;
dev = 1;
for (int i = 0; i < len; i++, mod *= 10, dev *= 10)
{
	int index = (number % mod) / dev;
}
*/

//基数排序
//时间复杂度:O(nd)
//空间复杂度:O(n)
void RadixSort(int arr[], int size)
{
	int maxData = arr[0];
	for (int i = 1; i < size; i++)
	{
		if (maxData < abs(arr[i]))
		{
			maxData = abs(arr[i]);
		}
	}

	int len = to_string(maxData).size();

	vector<vector<int>> vecs;
	int mod = 10;
	int dev = 1;

	for (int i = 0; i < len; mod *= 10, dev *= 10, i++)//O(d)数据的长度 也就是需要排序的数据中 位数最长的数据
	{
		vecs.resize(20);

		for (int j = 0; j < size; j++)//O(n)
		{
			//得到当前元素第i个位置的数字
			int index = arr[j] % mod / dev + 10;
			vecs[index].push_back(arr[j]);
		}

		//依次遍历所有的桶，把元素拷贝回原始的数组当中
		int idx = 0;
		for (auto vec : vecs)//O(20)
		{
			for (auto v : vec)//O(n)  O(20)*O(n) = O(n)
			{
				arr[idx++] = v;
			}
		}

		vecs.clear();
	}
}


int main()
{
	int arr[10];
	srand(time(NULL));

	for (int i = 0; i < 10; i++)
	{
		arr[i] = rand() % 1000 + 1;
	}

	arr[9] = -123;
	arr[6] = -99;

	for (int v : arr)
	{
		cout << v << " ";
	}
	cout << endl;

	RadixSort(arr, 10);

	for (int v : arr)
	{
		cout << v << " ";
	}
	cout << endl;
}