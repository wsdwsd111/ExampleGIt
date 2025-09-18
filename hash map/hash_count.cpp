#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;

int main() {
	unordered_map<string, int> hash;
	
	hash["faf"] = 1;
	hash["hello"] = 9;

	cout << hash["faf"] << endl;
	hash["faf"]++;
	cout << hash["faf"] << endl;
	if (hash.find("faf1") != hash.end()) {
		cout << "find" << endl;
	}

	return 0;
}