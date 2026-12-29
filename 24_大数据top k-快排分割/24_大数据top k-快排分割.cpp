#include<iostream>
using namespace std;

//快排分割函数
int Partation(int arr[], int begin, int end)
{
	int val = 0;
	int mid = (end - begin) / 2;
	if (arr[begin] > arr[end])
	{
		if (arr[end] > arr[mid])
		{
			val = arr[end];
		}
		else
		{
			if (arr[begin] > arr[mid])
			{
				val = arr[begin];
			}
			else
			{
				val = arr[mid];
			}
		}
	}
	else
	{
		if (arr[end] < arr[mid])
		{
			val = arr[end];
		}
		else
		{
			if (arr[mid] < arr[begin])
			{
				val = arr[begin];
			}
			else
			{
				val = arr[mid];
			}
		}
	}
	val = arr[begin];
	int i = begin;
	int j = end;

	while (i < j)
	{
		while (i<j && arr[j]>val)
		{
			j--;
		}
		if (i < j)
		{
			arr[i] = arr[j];
			i++;
		}

		while (i < j && arr[i] < val)
		{
			i++;
		}

		if (i < j)
		{
			arr[j] = arr[i];
			j--;
		}
	}
	arr[i] = val;
	return i;
}

//求 top k 的函数
void SelectTopK(int arr[], int begin, int end, int k)
{
	int pos = Partation(arr, begin, end);
	if (pos == k - 1)
	{
		return;
	}
	else if (pos > k - 1)
	{
		SelectTopK(arr, begin, pos - 1, k);
	}
	else
	{
		SelectTopK(arr, pos+1, end, k);
	}
}

int main()
{
	int arr[] = { 66,45,52,80,75,68,0,2,18,2 };
	int size = sizeof arr / sizeof arr[0];

	//求值最小的前三个元素
	int k = 3;
	SelectTopK(arr, 0, size - 1,k);

	for (int i = 0; i < k; i++)
	{
		cout << arr[i] << " ";
	}
	cout << endl;
}