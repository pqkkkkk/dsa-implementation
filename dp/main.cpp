#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <cstring>
#include <algorithm>
#include <cmath>
#include <climits>
using namespace std;
struct ele3 {
	int a;
	int b;
};
int MaxAscendingSubarray(vector<int> input, vector<int>& length) {
	int n = input.size();
	int t[25];
	for (int i = 0;i < n;i++) {
		for (int j = 0;j < i;j++) {
			if (input[i] >= input[j] && length[j] + 1 > length[i]) {
				length[i] = length[j] + 1;
				t[i] = j;
			}
		}
	}
	int res = 0;
	for (int i = 0;i < length.size();i++) {
		if (length[i] > res) {
			res = length[i];
		}
	}
	return res;
}
int CoinChange(int coins[], int n,int sum) {
	/*vector<long long> dp;
	dp.push_back(1);
	for (int i = 1;i <= sum;i++) {
		dp.push_back(0);
		for (int j = 0;j < n;j++) {
			if (coins[j] <= i) {
				dp[i] += dp[i - coins[j]];
			}
		}
	}
	return dp[sum];*/
	int table[50];
	memset(table, 0, sizeof(table));
	table[0] = 1;
	for (int i = 0; i < n; i++)
		for (int j = coins[i]; j <= sum; j++)
			table[j] += table[j - coins[i]];
	return table[sum];
}
bool SubsetSumProblem(vector<int> a, int s,bool dp[50][50]) {
	int n = a.size();
	for (int i = 0;i <= s;i++) {
		dp[0][i] = false;
	}
	for (int i = 0;i <= n;i++) {
		dp[i][0] = true;
	}
	for (int i = 1;i <= n;i++) {
		for (int j = 1;j <= s;j++) {
			if (a[i - 1] > j) {
				dp[i][j] = dp[i - 1][j];
			}
			else {
				if (dp[i - 1][j - a[i - 1]] == true || dp[i-1][j]==true) {
					dp[i][j] = true;
				}
				else {
					dp[i][j] = false;
				}
			}
		}
	}
	return dp[n][s];
}
int minOf3(int a, int b, int c) {
	if (a < b && a < c) {
		return a;
	}
	else if (b < c) {
		return b;
	}
	else {
		return c;
	}
}
int editDistance(string s, string t,int dp[50][50]) {
	int m = s.length(); int n = t.length();
	for (int i = 0;i <= n;i++) {
		dp[0][i] = i;
	}
	for (int i = 0;i <= m;i++) {
		dp[i][0] = i;
	}
	for (int i = 1;i <= m;i++) {
		string bef = s.substr(0, i);
		for (int j = 1;j <= n;j++) {
			string af = t.substr(0, j);
			if (s[i-1] == t[j-1]) {
				dp[i][j] = dp[i - 1][j - 1];
			}
			else {
				dp[i][j] = minOf3(dp[i][j - 1], dp[i - 1][j - 1], dp[i - 1][j]) + 1;
			}
		}
	}
	return dp[m][n];
}
int cutRod(int price[], int n,int dp[50][50]) {
	for (int i = 0;i <= n;i++) {
		dp[0][i] = 0;
		dp[i][0] = 0;
	}
	for (int i = 1;i <= n;i++) {
		for (int j = 1;j <= n;j++) {
			if (dp[i - 1][j] > dp[i][j - i] + price[i - 1]) {
				dp[i][j] = dp[i - 1][j];
			}
			else {
				dp[i][j] = dp[i][j - i] + price[i - 1];
			}
		}
	}
	return dp[n][n];
}
int NumberOfPaths(int m, int n,int dp[50][50]) {
	for (int i = 1;i <= m;i++) {
		dp[i][1] = 1;
	}
	for (int i = 1;i <= n;i++) {
		dp[1][i] = 1;
	}
	for (int i = 2;i <= m;i++) {
		for (int j = 2;j <= n;j++) {
			dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
		}
	}
	return dp[m][n];
}
int Unique_paths_in_a_Grid_with_Obstacles(int m, int n,int input[10][10],int dp[11][11]) {
	for (int i = 1;i <= m;i++) {
		dp[i][1] = 1;
		if (input[i - 1][0] == 1) {
			dp[i][1] = 0;
		}
	}
	for (int i = 1;i <= n;i++) {
		dp[1][i] = 1;
		if (input[0][i-1] == 1) {
			dp[1][i] = 0;
		}
	}
	for (int i = 2;i <= m;i++) {
		for (int j = 2;j <= n;j++) {
			dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
			if (input[i-1][j - 1] == 1) {
				dp[i][j] = 0;
			}
		}
	}
	return dp[m][n];
}
int knapSack(int w, int wt[], int val[], int n,int dp[25][25]) {
	for (int i = 0;i <= w;i++) {
		dp[0][i] = 0;
	}
	for (int i = 0;i <= n;i++) {
		dp[i][0] = 0;
	}
	for (int i = 1;i <= n;i++) {
		for (int j = 1;j <= w;j++) {
			dp[i][j] = dp[i - 1][j];
			if (wt[i-1]<= j && dp[i - 1][j - wt[i-1]] + val[i-1] > dp[i][j]) {
				dp[i][j] = dp[i - 1][j - wt[i-1]] + val[i-1];
			}
		}
	}
	return dp[n][w];
}
int equalPartition(int N, int arr[])
{
	int sum = 0;
	for (int i = N - 1;i >= 0;i--) {
		sum += arr[i];
	}
	if (sum % 2 != 0) {
		return 0;
	}
	int half = sum / 2;
	/*int dp[N + 1][half + 1];
	for (int i = 0;i <= half;i++) {
		dp[0][i] = 0;
	}
	for (int i = 0;i <= N;i++) {
		dp[i][0] = 1;
	}

	for (int i = 1;i <= N;i++) {
		for (int j = 1;j <= half;j++) {
			if (arr[i - 1] > j) {
				dp[i][j] = dp[i - 1][j];
			}
			else {
				dp[i][j] = dp[i - 1][j - arr[i - 1]];
				if (dp[i - 1][j] == 1) {
					dp[i][j] = dp[i - 1][j];
				}
			}
		}
	}
	return dp[N][half];*/
}
bool stringExist(string s,vector<string> B) {
	bool flag = false;
	int i = 0;
	while (i < B.size() && flag == false) {
		if (B[i].compare(s) == 0) {
			flag = true;
		}
		i++;
	}
	return flag;
}
int wordBreak(string A, vector<string> B,int dp[25]) {
	int n = A.length();
	for (int i = 0;i < n;i++) {
		if (dp[i] == 0) {
			string temp = A.substr(0, i + 1);
			if (stringExist(temp, B) == true) {
				dp[i] = 1;
			}
		}
		if (dp[i] == 1) {
			for (int j = i + 1;j < n;j++) {
				string temp = A.substr(i + 1, j - i);
				if (stringExist(temp, B) == true) {
					dp[j] = 1;
					if (j == n - 1) {
						return 1;
					}
				}
			}
		}
	}
	
	return dp[n - 1];
}
vector<int> DistinctSum(vector<int> nums,int dp[50][50]) {
	int sum = 0;
	int n = nums.size();
	vector<int> res;
	for (int i = 0;i < n;i++) {
		sum += nums[i];
	}
	for (int i = 0;i <= sum;i++) {
		dp[0][i] = 0;
	}
	for (int i = 0;i <= n;i++) {
		dp[i][0] = 1;
	}
	for (int i = 1;i <= n;i++) {
		for (int j = 1;j <= sum;j++) {
			if (nums[i - 1] > j) {
				dp[i][j] = dp[i - 1][j];
			}
			else {
				if (dp[i - 1][j] == 1 || dp[i - 1][j - nums[i - 1]] == 1) {
					dp[i][j] = 1;
				}
				else {
					dp[i][j] = 0;
				}
			}
		}
	}
	for (int i = 0;i <= sum;i++) {
		if (dp[n][i] == 1) {
			res.push_back(i);
		}
	}
	return res;
}
int lcs(int n, int m, string s1, string s2,int dp[50][50]) {
	for (int i = 0;i <= m;i++) {
		dp[0][i] = 0;
	}
	for (int i = 0;i <= n;i++) {
		dp[i][0] = 0;
	}
	for (int i = 1;i <= n;i++) {
		for (int j = 1;j <= m;j++) {
			if (s1[i - 1] == s2[j - 1]) {
				dp[i][j] = dp[i - 1][j - 1] + 1;
			}
			else {
				dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
			}
		}
	}
	return dp[n][m];
}
int LongestPalinSub(string A, int dp[50][50]) {
	string r = A;
	reverse(r.begin(), r.end());
	memset(dp,0, sizeof(dp));

	for (int i = 1;i <= A.length();i++) {
		for (int j = 1;j <= r.length();j++) {
			if (A[i-1] == r[j-1]) {
				dp[i][j] = dp[i - 1][j - 1] + 1;
			}
			else {
				dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
			}
		}
	}
	return dp[A.length()][r.length()];
}
void Balo1(int a[],int n, int w, int dp[50][50]) {
	for (int i = 0;i <= w;i++) {
		dp[0][i] = 0;
	}
	for (int i = 0;i <= n;i++) {
		dp[i][0] = 1;
	}
	int pos[25][25];
	for (int i = 1;i <= n;i++) {
		for (int j = 1;j <= w;j++) {
			dp[i][j] = dp[i-1][j];
			pos[i][j] = -1;
			
			if(a[i-1]<=j) {
				if (dp[i - 1][j - a[i - 1]] == 1) {
					dp[i][j] = 1;
					pos[i][j] = i - 1;
				}
				
			}
		}
	}
	int res = w;
	while (dp[n][res] == 0) {
		res--;
	}
	cout << res << endl;
	int order = n;
	stack<int> selected;
	while (order > 0) {
		if (pos[order][res] != -1) {
			selected.push(pos[order][res]);
			res = res - a[pos[order][res]];
		}
		order--;
	}
	while (!selected.empty()) {
		cout << selected.top() << " ";
		selected.pop();
	}
}
long long PaintingTheFence(int n, int k,long long dp[50]) {
	dp[0] = 0;
	dp[1] = k;
	dp[2] = k * k;
	long long mod = pow(10, 9) + 7;
	for (int i = 3;i <= n;i++) {
		dp[i] = ((dp[i - 1] + dp[i - 2]) * (k - 1))%mod;
	}
	return dp[n];
}
void DAUMO(int m, int n, int a[25][25]) {
	int dp[25][25];
	pair<int, int> pos[25][25];

	dp[0][0] = a[0][0];
	for (int i = 1;i < m;i++) {
		dp[i][0] = dp[i - 1][0] + a[i][0];
		pos[i][0].first = i;
		pos[i][0].second = 1;
	}
	for (int i = 1;i < n;i++) {
		dp[0][i] = dp[0][i - 1] + a[0][i];
		pos[0][i].first = 1;
		pos[0][i].second = i;
	}
	for (int i = 1;i < m;i++) {
		for (int j = 1;j < n;j++) {
			dp[i][j] = a[i][j];
			if (dp[i - 1][j] > dp[i][j - 1]) {
				dp[i][j] += dp[i - 1][j];
				pos[i][j].first = i;
				pos[i][j].second = j + 1;
			}
			else {
				dp[i][j] += dp[i][j - 1];
				pos[i][j].first = i + 1;
				pos[i][j].second = j;
			}
		}
	}
	cout << dp[m - 1][n - 1] << endl;
	stack<pair<int, int>> selected_pos;
	selected_pos.push({ m, n });
	int x = m - 1;
	int y = n - 1;
	while (x >= 0 && y >= 0) {
		selected_pos.push({ pos[x][y].first, pos[x][y].second });
		x = pos[x][y].first-1;
		y = pos[x][y].second-1;
	}

	while (!selected_pos.empty()) {
		cout << selected_pos.top().first << " " << selected_pos.top().second << endl;
		selected_pos.pop();
	}
}
int olp_dpbasic_6(int n, int c, vector<int> a ) {
	vector<long long> expense(n, LLONG_MAX);
	expense[0] = 0;
	for (int i = 1;i < n;i++) {
		for (int j = 0;j < i;j++) {
			long long cost = (a[i] - a[j]) * (a[i] - a[j]) + c + expense[j];
			expense[i] = min(expense[i], cost);
		}
	}
	return expense[n - 1];
}
int olp_dpbasic_5(int s) { // 7/20 testcase
	if (s < 3) {
		return 0;
	}
	if (s >= 3 && s <= 5) {
		return 1;
	}
	vector<int> dp(s,1);
	int res = 0;
	for (int i = 6;i <= s;i++) {
		for (int left = 3, right = i - 3;left<=i-3 && right>=3;left++, right--) {
			dp[i - 3] += dp[left - 3] * dp[right - 3];
		}
			
	}
	return dp[s - 3];
}
int olp_dpbasic_5_cach2(int s) { // 20/20 testcase
	vector<int> dp(s+1,0);
	dp[0] = 1;
	for (int i = 3;i <= s;i++) {
		for (int j = 3;j <= i;j++) {
			dp[i] += dp[i - j];
		}
	}
	return dp[s];
}
int olp_dp_basic4_myway(int n, int a[50][50]) {
	vector<int> dp(n,0);
	int t = 0;
	int x = 0;
	if (a[0][0] >= a[0][1]) {
		dp[0] = a[0][2];
		t = a[0][0];
		x = a[0][1];

	}
	
	for (int i = 1;i < n;i++) {
		if (abs(a[i][0] - t) < abs(a[i][1] - x)) {
			dp[i] = dp[i - 1];
			
		}
		else {
			t = a[i][0];
			x = a[i][1];
			for (int j = 0;j < i;j++) {
				if (abs(a[i][0] - a[j][0]) >= abs(a[i][1] - a[j][1])) {
					dp[i] = max(dp[i], dp[j] + a[i][2]);
				}
			}
		}
	}
	return dp[n - 1];
}
int olp_dp_basic3_myway(int n, int x, vector<ele3> jump) {
	vector<vector<bool>> dp(n + 1, vector<bool>(x + 1, false));
	for (int i = 0;i <= x;i++) {
		dp[0][i] = 0;
	}
	for (int i = 0;i <= n;i++) {
		dp[i][0] = 0;
	}
	dp[0][0] = 1;
	for (int i = 1;i <= n;i++) {
		for (int j = 1;j <= x;j++) {
			dp[i][j] = 0;
			if (dp[i - 1][j - jump[i - 1].a] == 1 && j-jump[i-1].a>=0) {
				dp[i][j] = 1;
			}
			if (dp[i - 1][j - jump[i - 1].b] == 1 && j - jump[i - 1].b >= 0) {
				dp[i][j] = 1;
			}
		}
	}
	return dp[n][x];
}
int olp_dpbasic2_myway(int n,int s, vector<int> time) {
	vector<vector<int>> dp(n + 1, vector<int>(s + 1, 0));
	for (int i = 0;i <= n;i++) {
		dp[i][0] = 1;
	}
	for (int i = 1;i <= n;i++) {
		for (int j = 1;j <= s;j++) {
			dp[i][j] = dp[i - 1][j];
			if (j - time[i - 1] >= 0) {
				if (dp[i - 1][j - time[i - 1]] == 1) {
					dp[i][j] = 1;
				}
			}
		}
	}
	int res = s;
	while (dp[n][res] == 0 && res >0) {
		res--;
	}
	return res;
}
int main() {
	int n = 0; cin >> n;
	int sum = 0;
	vector<int> time(n);
	for (int i = 0;i < n;i++) {
		cin >> time[i];
		sum += time[i];
	}
	int min = olp_dpbasic2_myway(n, sum / 2, time);
	cout << max(min, sum - min);
}