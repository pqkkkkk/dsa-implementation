#include <iostream>
#include<string>
#include <vector>
#include <algorithm>
using namespace std;

void QuickSortImp(int a[], int L, int R);

void hoanVi(int& a, int& b) {
	int temp = a;
	a = b;
	b = temp;
}
int chiSoMax(int a[], int n) {
	int csmax;
	if (n < 1) {
		csmax = -1;
	}
	else if (n == 1) {
		csmax = 0;
	}
	else {
		csmax = chiSoMax(a, n - 1);
		if (a[csmax] < a[n - 1]) {
			csmax = n - 1;
		}
	}
	return csmax;
}
void sapXepTang(int a[], int n) {
	if (n > 1) {
		sapXepTang(a, n - 1);
		if (a[n - 2] > a[n - 1]) {
			int x = a[n - 2]; a[n - 2] = a[n - 1]; a[n - 1] = x;
			sapXepTang(a, n - 1);
		}
	}
}
void QuickSort(int a[], int n) {
	QuickSortImp(a, 0, n - 1);
}
void QuickSortImp(int a[], int L, int R) {
	int i = L, j = R, x = a[(L + R) / 2];
	do {
		while (a[i] < x) {
			i++;
		}
		while (a[j] > x) {
			j--;
		}
		if (i <= j) {
			hoanVi(a[i], a[j]);
			i++;
			j--;
		}
	} while (i <= j);
	if (L < j) {
		QuickSortImp(a, L, j);
	}
	if (i < R) {
		QuickSortImp(a, i, R);
	}
}
int logn(int n) {
	if (n == 1) {
		return 0;
	}
	else {
		return 1 + logn(n/2);
	}
}
int MaxInArray(int a[], int n)
{
	int x;
	if (n == 1)
		return a[0];
	else
		x = MaxInArray(a, n - 1);
	if (x > a[n - 1])
		return x;
	else
		return a[n - 1];
}
int SumDigit(int n) {
	int temp = n;
	int number = 0;
	while (temp != 0) {
		number += temp % 10;
		temp = temp / 10;
	}
	return number;
}
void FindBinarySequence(int n,string res,vector<string> binary) {
	if (n == 0) {
		cout << res << endl;
		return;
	}
	for (int i = 0;i < 2;i++) {
		string newstr;
		if (i == 0) {
			newstr = res + '0';
		}
		else {
			newstr = res + '1';
		}
		FindBinarySequence(n - 1,newstr,binary);
	}
}
void FindBinarySumFirstEqualToSumLast(int n,string res,int number0,int number1,int last0,int last1) {
	if (n == 0) {
		if (last0 == number0 && last1 == number1) {
			cout << res << endl;
		}
		return;
	}
	
	for (int i = 0;i < 2;i++) {
		string newstr;
		
		if (i == 0) {
				newstr = res + '0';
				FindBinarySumFirstEqualToSumLast(n - 1, newstr, number0, number1, last0+1, last1);
				
				
		}
		if (i == 1) {
				newstr = res + '1';
				FindBinarySumFirstEqualToSumLast(n - 1, newstr, number0, number1, last0, last1+1);
			
		}
		
	}
}
void FindAllSequence(int n, vector<string> binary) {
	for (int i = 0;i < binary.size();i++) {
		int number0 = 0, number1 = 0;
		for (int j = 0;j < binary[i].length();j++) {
			if (binary[i][j] == '0') {
				number0++;
			}
			else {
				number1++;
			}
		}
		FindBinarySumFirstEqualToSumLast(n, binary[i], number0, number1, 0, 0);
	}
}
void Print_all_possible_expressions_that_evaluate_to_a_target(int n,string input,string res, int target,int sum,int index) {
	
	if (n == input.length()) {
		if (sum == target) {
			cout << res << " " << endl;
		}
		return;
	}
	
		string newstr;
		
		if (n != 0) {
			
				newstr = res+ '+';
				newstr += input[n];
				Print_all_possible_expressions_that_evaluate_to_a_target(n + 1, input, newstr, target,sum+stoi(input.substr(index,1)),index+1);
		
				newstr= res+ '-';
				newstr += input[n];	
				Print_all_possible_expressions_that_evaluate_to_a_target(n + 1, input, newstr, target,sum-  stoi(input.substr(index, 1)),index+1);
			
				newstr = res + '*';
				newstr += input[n];
				Print_all_possible_expressions_that_evaluate_to_a_target(n + 1, input, newstr, target, sum * stoi(input.substr(index, 1)),index+1);
		}
		else {
			newstr += input[n];
			Print_all_possible_expressions_that_evaluate_to_a_target(n + 1, input, newstr, target, sum + stoi(input.substr(index, 1)),index+1);
		}
}
int Lucky_Number(vector<int>& set,int n,int i) {
	if (i >= n) {
		if (set[set.size() - 1] == n) {
			return 1;
		}
		else {
			return 0;
		}
	}
	for (int j = i - 1;j < set.size();j+=i) {
		set.erase(set.begin() + j);
	}
	Lucky_Number(set, n, i+1);
}
void PascalTriangle(int**& triangle,int n,int i) {
	if (i == n) {
		return;
	}
	for (int k = 0;k < i+1;k++) {
		if (k == 0) {
			triangle[i][k] = triangle[i - 1][k];
		}
		else {
			if (k > i - 1) {
				triangle[i][k] = triangle[i - 1][k - 1];
			}
			else {
				triangle[i][k] = triangle[i - 1][k - 1] + triangle[i - 1][k];
			}
		}
	}
	PascalTriangle(triangle, n , i + 1);
}
void SumOfEleGreaterThanBefore(vector<int> a, int pos,int& res) {
	int n = a.size();
	if (pos == n) {
		return;
	}
	if (a[pos] > a[pos - 1]) {
		res += a[pos];
	}
		SumOfEleGreaterThanBefore(a, pos + 1,res);
}
void find_permutation(string s,int index,string out) {
	if (index == s.length() - 1) {
		cout << out << endl;
		return;
	}
	int curindex = index;
	for (int i = index;i < s.length();i++) {
		swap(out[curindex], out[i]);
		find_permutation(s, index + 1, out);
	}
}
int main()
{
	string s;
	cin >> s;
	find_permutation(s, 0, s);
	return 0;
}