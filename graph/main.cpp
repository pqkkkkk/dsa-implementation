#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <stack>
#include <queue>

using namespace std;

vector<vector<int>> findAdjMatrix(string file1)
{
	vector<vector<int>> result;
	ifstream reader(file1, ios::in);
	string buffer;
	getline(reader, buffer);
	int vertice_number = stoi(buffer);

	while (!reader.eof())
	{
		vector<int> line;
		getline(reader, buffer);
		stringstream ss(buffer);
		string temp;
		while (ss >> temp)
		{
			int value = stoi(temp);
			line.push_back(value);
			
		}

		result.push_back(line);
	}
	reader.close();

	return result;
}

vector<vector<int>> findAdjList(string file2)
{
	vector<vector<int>> result;
	ifstream reader(file2, ios::in);
	string buffer;
	getline(reader, buffer);
	int vertice_number = stoi(buffer);

	while (!reader.eof())
	{
		vector<int> line;
		getline(reader, buffer);
		if (buffer == "") {
			result.push_back(line);
		}
		else
		{
			stringstream ss(buffer);
			string temp;
			while (ss >> temp)
			{
				int value = stoi(temp);
				line.push_back(value);

			}
			result.push_back(line);
		}
	}
	reader.close();

	return result;
}

bool isDirectedGraph(vector<vector<int>> adj_list)
{
	bool result = true;
	return result;
}

vector<int> bfs(vector<vector<int>> adj_matrix,int source)
{
	queue<int> q;
	vector<int> visited(adj_matrix.size(), 0);
	vector<int> result;
	q.push(source);
	visited[source - 1] = 1;

	while (!q.empty())
	{
		int top = q.front();
		q.pop();
		result.push_back(top);

		for (int i = 0;i < adj_matrix.size();i++)
		{
			if (adj_matrix[top-1][i] == 1 && visited[i]!= 1)
			{
				q.push(i + 1);
				visited[i] = 1;
			}
		}

	}
	return visited;
}
vector<int> dfs(vector<vector<int>> adj_matrix, int source)
{
	stack<int> q;
	vector<int> visited(adj_matrix.size(), 0);
	vector<int> result;
	q.push(source);
	visited[source - 1] = 1;

	while (!q.empty())
	{
		int top = q.top();
		q.pop();
		result.push_back(top);

		for (int i = 0;i < adj_matrix.size();i++)
		{
			if (adj_matrix[top - 1][i] == 1 && visited[i] != 1)
			{
				q.push(i + 1);
				visited[i] = 1;
				
			}
		}
	}
	return result;
}
void DFSUntil(int v, vector<vector<int>> adj_matrix, vector<int>& result,vector<bool>& visited)
{
	visited[v] = true;
	result.push_back(v);

	for (int i = 0;i < adj_matrix.size();i++)
	{
		if (adj_matrix[v][i] == 1 && visited[i] == false)
			DFSUntil(i, adj_matrix, result, visited);
	}
}
vector<int> recursionDFS(vector<vector<int>> adj_matrix)
{
	vector<bool> visited(adj_matrix.size(), false);
	vector<int> result;

	for (int i = 0;i < adj_matrix.size();i++)
	{
		if (visited[i] == false)
		{
			result.push_back(i);
			DFSUntil(i, adj_matrix, result,visited);
		}
	}
}
// Thuật toán Prim tìm cây khung ngắn nhất
void primSpanningTree(vector<vector<int>> adj_matrix, int source)
{
	int n = adj_matrix.size();
	vector<int> parent;
	vector<int> length;
	vector<int> mst_set(n, 0);
	for (int i = 0;i < n;i++)
	{
		length[i] = adj_matrix[source][i];
		parent[i] = source;
	}
	mst_set[source-1] = 1;
	int mst = 1;

	while (mst <= n)
	{
		int smallest = 0;

		for (int i = 0;i < n;i++)
		{
			if (length[i] < length[smallest] && mst_set[i] == 0)
			{
				smallest = i;
			}
			mst_set[smallest] = 1;
		}

		for (int i = 0;i < n;i++)
		{
			if (adj_matrix[smallest][i] < length[i] && mst_set[i] == 0)
			{
				length[i] = adj_matrix[smallest][i];
				parent[i] = smallest + 1;
			}
		}
		mst++;
	}

}
// Số thành phần liên thông
int numberOfConnectedComponents(vector<vector<int>> adj_matrix)
{
	int res = 0;
	int n = adj_matrix.size();
	vector<int> visited(adj_matrix.size(), 0);
	

	for (int i = 0;i < n;i++)
	{
		if (visited[i] == 0)
		{
			visited[i] = 1;
			res++;
			bfs(adj_matrix, i);
		}
	}

	return res;
}

// Kiểm tra một đồ thị vô hướng có chu trình hay không
bool cycleDFS(int v,vector<vector<int>> adj_list, vector<bool> visited, int parent)
{
	for (int i = 0;i < adj_list[v].size();i++)
	{
		if (visited[adj_list[v][i]] == false)
		{
			if (cycleDFS(adj_list[v][i], adj_list, visited, v))
				return true;
		}
		else if (adj_list[v][i] != parent)
			return true;
	}
	return false;
}
bool detectCycle(vector<vector<int>> adj_list)
{
	vector<bool> visited(adj_list.size(), false);

	for (int u = 0;u < adj_list.size();u++)
	{
		if (visited[u] == false)
		{
			if (cycleDFS(u, adj_list, visited, -1))
				return true;
		}
	}
	return false;
}
vector<int> dijkstraShortestPath(vector<vector<int>> adj_matrix, int source)
{
	int v = adj_matrix.size();
	vector<int> length(v);
	vector<int> set(v, 0);
	vector<int> parent(v,0);
	int number_of_set = 0;
	parent[source] = source;

	for (int i = 0;i < v;i++)
	{
		length[i] = adj_matrix[source][i];
		length[source] = 0;
	}

	while (number_of_set < v)
	{
		int smallest = 0;

		for (int i = 1;i < v;i++)
		{
			if (length[i] < length[smallest] && set[i] == 0)
				smallest = i;
		}

		set[smallest] = 1;

		for (int i = 0;i < v;i++)
		{
			if (length[i] > adj_matrix[smallest][i] + length[smallest])
			{
				length[i] = adj_matrix[smallest][i] + length[smallest];

			}
		}

		number_of_set++;
	}

	return length;

}
int main()
{
	string file1 = "graph1.txt";
	string file2 = "graph2.txt";
	vector<vector<int>> adj_matrix = findAdjMatrix(file1);
	int vertice_number = adj_matrix.size();
	int edge_number = 0;
	vector<vector<int>> adj_list = findAdjList(file2);

	vector<int> bfs_traversal = bfs(adj_matrix, 2);

	for (int i = 0;i < bfs_traversal.size();i++)
	{
		cout << bfs_traversal[i] << " ";
	}

	vector<vector<int>> adj[10];
	return 0;
}