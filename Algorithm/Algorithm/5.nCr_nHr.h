#include <vector>
using namespace std;


template<typename T>
void _nCr(const vector<T>& arr, int r, int start, vector<T>& curr, vector<vector<T>>& ret)
{
	if (curr.size() == r)
	{
		ret.push_back(curr);
		return;
	}

	for (int i = start; i < arr.size(); ++i)
	{
		curr.push_back(arr[i]);
		_nCr(arr, r, i + 1, curr, ret);
		curr.pop_back();
	}
}

template<typename T>
void nCr(const vector<T>& arr, int r, vector<vector<T>>& ret)
{
	vector<T> curr;
	_nCr(arr, r, 0, curr, ret);
}











template<typename T>
void _nHr(const vector<T>& arr, int r, int start, vector<T>& curr, vector<vector<T>>& ret)
{
	if (curr.size() == r)
	{
		ret.push_back(curr);
		return;
	}

	for (int i = start; i < arr.size(); ++i)
	{
		curr.push_back(arr[i]);
		_nHr(arr, r, i, curr, ret);
		curr.pop_back();
	}
}

template<typename T>
void nHr(const vector<T>& arr, int r, vector<vector<T>>& ret)
{
	vector<T> curr;
	_nHr(arr, r, 0, curr, ret);
}



















int nCr_count(int n, int r)
{
	int out = 1;
	for (int i = n; i > n - r; --i)
	{
        out = out * i			// n, n-1, n-2 .. 
			/ (n - i + 1);		// 1, 2, 3, .. r
	}

	return out;
}


int nHr_count(int n, int r)
{
	return nCr_count(n + r - 1, r);
}