#include <iostream>
#include<vector>
using namespace std;


int linearSearch(vector <int> arr,int num)
{

	for (int i = 0; i < arr.size(); i++)
	{
		if (arr[i]==num)
		{
			return i;
		}
	}
	return -1;

}
int binarySearch(vector <int> arr, int num)
{
	int low = 0;
	int high = arr.size();
	
	while (low<=high)
	{
		int mid = (low + high) / 2;
		if (arr[mid] == num)
		{
			return mid;
		}
		else if (arr[mid]>num)
		{
			high = mid - 1;
		}
		else if (arr[mid] < num)
		{
			low = mid + 1;
		}
	}
	return -1;
}
int main()
{
	int n;
	int SearchedNumber;
	cin >> n;
	vector<int> arr(n);
	for (int i = 0; i < n; i++)
	{
		cin >> arr[i];
	}

	cout << "enter number you want to search ";
	cin >> SearchedNumber;
	if (linearSearch(arr , SearchedNumber)!=-1)
	{
		cout << "your number is found at index :" << linearSearch(arr, SearchedNumber);
	}
	else
	{
		cout << "number not found";
	}
}

