#include<iostream>
using namespace std;

//二分搜索递归实现

int BinarySeach(int arr[], int i, int j, int val)
{
	if (i > j)
		return -1;

	int mid = (i + j) / 2;
	if (arr[mid] == val)
	{
		return mid;
	}
	else if (arr[mid] > val)
	{
		return BinarySeach(arr, i, mid - 1, val);
	}
	else
	{
		return BinarySeach(arr, mid + 1, j, val);
	}
}


//二分搜索非递归实现
int BinarySeach(int arr[], int size, int val)
{
	return BinarySeach(arr, 0, size - 1, val);
#if 0
	int first = 0;
	int last = size - 1;

	while (first <= last)
	{
		int mid = (first + last) / 2;
		if (arr[mid] == val)
		{
			return mid;
		}
		else if (arr[mid] > val)
		{
			last = mid - 1;
		}
		else//arr[mid] < val
		{
			first = mid + 1;
		}
	}
	return -1;
#endif
}


int main() 
{
	int arr[] = { 12,25,34,39,45,57, 63,78,82,96,100 };
	int size = sizeof(arr) / sizeof(arr[0]);
	cout << BinarySeach(arr, size, 39) << endl;
	cout << BinarySeach(arr, size, 12) << endl;
	cout << BinarySeach(arr, size, 100) << endl;
	cout << BinarySeach(arr, size, 57) << endl;
	cout << BinarySeach(arr, size, 64) << endl;
}


#if 0
//递归 解决阶乘
int func(int n)
{
	if (n <= 1)
	{
		return 1;
	}
	else
	{
		return n * func(n - 1);
	}
}

int main()
{
	cout << func(4) << endl;
}
#endif