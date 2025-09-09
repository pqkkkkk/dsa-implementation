#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

const int TABLE_SIZE = 100;
struct Company
{
	string name;
	string tax_code;
	string address;
};

vector<Company> readCompanyList(string file_name)
{
	vector<Company> result;

	ifstream reader(file_name, ios::in);
	string name_infors;
	getline(reader, name_infors);
    
	while (!reader.eof())
	{
		string buffer;
		Company temp;
		getline(reader, buffer);
		int spot1 = buffer.find_first_of('|', 0);
		int spot2 = buffer.find_first_of('|', spot1 + 1);
		string name = buffer.substr(0, spot1 - 1);
		string mst = buffer.substr(spot1 + 1, spot2 - spot1-1);
		string address = buffer.substr(spot2 + 1, buffer.length() - spot2);
		temp.name = name;
		temp.tax_code = mst;
		temp.address = address;
		result.push_back(temp);
	}
	reader.close();

	return result;
}
long long hashString(string company_name)
{
	string s = "";

	for (int i = 0;i < company_name.length();i++)
	{
		if (company_name[i] != ' ')
		{
			s += company_name[i];
		}
	}

	long long mod = 1000000009;
	long long result = 0;
	int length = company_name.length();
	
	int p = 31;

	if (length > 20) s = company_name;
	else s = company_name.substr(length - 20, 20);

	for (int i = 0;i < s.length();i++)
	{
		result = (result * p + (s[i] - 'a' + 1)) % mod;
	}

	return result;
}
Company* createHashTable(vector<Company> list_company)
{
	Company* result = new Company[TABLE_SIZE];

	return result;
}
int main()
{
	string file_name = "input.txt";
	vector<Company> company_list = readCompanyList(file_name);

	

	cout << hashString(company_list[0].name);
}
