#include <iostream>
#include <vector>

int shift_count(std::vector<int>& arr)
{
	int l = 0, r = arr.size();
	while (r - l > 1)
	{
		int m = (l + r) / 2;
		if (arr[m] > arr[l])
			l = m;
		else
			r = m;
	}
	return (l + 1) % arr.size();
}

int find_element(std::vector<int>& arr, int elem)
{
	int shift = shift_count(arr);

	int l = 0, r = arr.size();
	while (r - l > 1)
	{
		int m = (l + r) / 2;
		if (arr[(m + shift) % arr.size()] > elem)
			r = m;
		else
			l = m;
	}

	return (l + shift) % arr.size();
}

int main()
{
	int n;
	std::cin >> n;
	std::vector<int> arr(n);
	for (int i = 0; i < n; i++)
	{
		std::cin >> arr[i];
	}
	int elem;
	std::cin >> elem;
	std::cout << find_element(arr, elem);
}