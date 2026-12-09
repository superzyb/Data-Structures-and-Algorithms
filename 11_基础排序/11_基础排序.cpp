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

//插入排序算法  时间复杂度 ：最坏、平均O(n^2) 最好O(n)  空间复杂度：O(1)  稳定

void InsertSort(int arr[], int size)
{
	for (int i = 1; i < size; i++)//O(n)
	{
		int val = arr[i];
		int j = i - 1;
		for (; j >= 0; j--)//O(n)
		{
			if (arr[j] <= val)
			{
				break;
			}
			arr[j + 1] = arr[j];
		}
		arr[j + 1] = val;
	}
}

#if 0
void InsertSort(int arr[], int size)
{

	for (int i = 1; i < size; i++)
	{
		int j = i;
		//int val = arr[i];
		while (j > 0 && arr[j] <= arr[j - 1])
		{
			int temp = arr[j];
			arr[j] = arr[j - 1];
			arr[j - 1] = temp;
			j--;
		}
	}
}
#endif

//希尔排序
void ShellSort(int arr[], int size)
{
	for (int gap = size / 2; gap > 0; gap /= 2)
	{
		for (int i = gap; i < size; i++)//O(n)
		{
			int val = arr[i];
			int j = i - gap;
			for (; j >= 0; j-= gap)//O(n)
			{
				if (arr[j] <= val)
				{
					break;
				}
				arr[j + gap] = arr[j];
			}
			arr[j + gap] = val;
		}
	}
	
}

#if 0
void ShellSort(int arr[], int size)
{
	for (int gap = size / 2; gap > 0; gap /= 2)
	{
		for (int i = gap; i < size; i++)
		{
			int j = i;
			//int val = arr[i];
			while (j >= gap && arr[j] < arr[j - gap])
			{
				int temp = arr[j];
				arr[j] = arr[j - gap];
				arr[j - gap] = temp;
				j-=gap;
			}
		}
	}
	
}
#endif
#if 0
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

	ShellSort(arr, 10);

	for (int v : arr)
	{
		cout << v << " ";
	}
	cout << endl;
}
#endif

int main()
{
	const int COUNT = 100000;
	int* arr = new int[COUNT];
	int* brr = new int[COUNT];
	int* crr = new int[COUNT];
	int* drr = new int[COUNT];

	srand(time(NULL));

	for (int i = 0; i < COUNT; i++)
	{
		int val = rand() % COUNT;
		arr[i] = val;
		brr[i] = val;
		crr[i] = val;
		drr[i] = val;
	}

	clock_t begin, end;

	begin = clock();
	BubbleSort(arr, COUNT);
	end = clock();
	cout << "BubbleSort spend:" << (end - begin) * 1.0 / CLOCKS_PER_SEC << "s" << endl;

	begin = clock();
	ChoiceSort(brr, COUNT);
	end = clock();
	cout << "ChoiceSort spend:" << (end - begin) * 1.0 / CLOCKS_PER_SEC << "s" << endl;

	begin = clock();
	InsertSort(crr, COUNT);
	end = clock();
	cout << "InsertSort spend:" << (end - begin) * 1.0 / CLOCKS_PER_SEC << "s" << endl;

	begin = clock();
	ShellSort(drr, COUNT);
	end = clock();
	cout << "ShellSort spend:" << (end - begin) * 1.0 / CLOCKS_PER_SEC << "s" << endl;
}