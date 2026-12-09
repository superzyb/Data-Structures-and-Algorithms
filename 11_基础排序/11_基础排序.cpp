#include<iostream>
#include<stdlib.h>
#include<ctime>
using namespace std;

//冒泡排序算法 时间复杂度O(n^2) 空间复杂度O(1)
void BubbleSort(int arr[], int size)
{
	for (int i = 0; i < size-1; i++)//趟数 O(n)
	{
		bool flag = false;
		//一趟的处理  如果没有做任何的数据交换，那么说明数据已经有序了
		for (int j = 0; j < size - 1-i; j++) //O(n)
		{
			if (arr[j] > arr[j + 1])
			{
				int temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
				flag = true;
			}
		}
		if (!flag)
		{
			//如果没有做任何的数据交换，那么说明数据已经有序了
			return;
		}
	}
}

//选择排序算法 时间复杂度O(n^2)  空间复杂度O(1)
void ChoiceSort(int arr[], int size)
{
	for (int i = 0; i < size - 1; i++)//O(n)
	{
		int min = arr[i];//代表假设的最小值
		int k = i;//最小值的下标
		for (int j = i+1; j < size; j++)//O(n)
		{
			if (arr[j] < min)
			{
				min = arr[j];
				k = j;
			}
		}
		//找到后面剩余序列中的最小值，和开始位置进行交换
		if (k != i)
		{
			int temp = arr[i];
			arr[i] = arr[k];
			arr[k] = temp;
		}
	}
}


int main()
{
	int arr[10];
	srand(time(NULL));

	for (int i = 0; i < 10; i++)
	{
		arr[i] = rand() % 100 + 1;
	}

	for (int v : arr)
	{
		cout << v << " ";
	}
	cout << endl;

	ChoiceSort(arr, 10);

	for (int v : arr)
	{
		cout << v << " ";
	}
	cout << endl;
}