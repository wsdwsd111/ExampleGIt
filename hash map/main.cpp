/*
哈希表的底层实现结构是一个顺序表，每个位置被称为一个槽，存储一个键值对
解决哈希冲突的解决方案
1.开放定址法：一旦发生冲突，就去寻找下一个空的地址，只要哈希表足够大，总能找到一个空的位置，并记录下来作为他的哈希值 f（x）
2.链地址法：产生冲突后，不换位置，还是在原来的位置，只是把哈希值相同的用链表串联起来
*/
#include <iostream>

using namespace std;

template<typename KeyType,typename ValueType>
class HashNode {
public:
	KeyType key;
	ValueType value;
	HashNode* next;

	HashNode(const KeyType& key, const ValueType& value) {
		this->key = key;
		this->value = value;
		this->next = NULL;
	}
};

template<typename KeyType, typename ValueType>  //模板定义，
class HashTable {
private:
	int size;//哈希表数组的大小
	HashNode<KeyType, ValueType>** table;  //存储哈希表节点的数组，数组是动态分配的，每个数组元素是指向链表头的指针

	int hash(const KeyType& key) const {
		int hashkey = key % size;
		if (hashkey < 0) {
			hashkey += size;
		}
		return hashkey;
	}

public:
	HashTable(int size = 256);
	~HashTable();
	void insert(const KeyType& key, const ValueType& value); //插入是不能被修改，插入的是键值对的本体
	void remove(const KeyType& key);
	bool find(const KeyType& key, ValueType& value) const;


};
template<typename KeyType, typename ValueType>
HashTable<KeyType,ValueType>::HashTable(int size) {
	this->size = size;
	this->table = new HashNode<KeyType, ValueType>*[size];
	for (int i = 0; i < size; ++i) {
		this->table[i] = NULL;
	}
	

}

template<typename KeyType, typename ValueType>
HashTable<KeyType, ValueType>::~HashTable() {
	for (int i = 0; i < size; ++i) {
		if (table[i]) {
			HashNode<KeyType, ValueType>* current = table[i];
			while (current) {
				HashNode<KeyType, ValueType>* next = current->next;
				delete current;
				current = next;
			}
			table[i] = NULL;
		}
	}
	delete table;
	table = NULL;

}

template<typename KeyType, typename ValueType>
void HashTable<KeyType, ValueType>::insert(const KeyType& key, const ValueType& value) {
	int index = hash(key);
	HashNode<KeyType, ValueType>* now = new HashNode<KeyType, ValueType>(key, value);
	if (table[index] == NULL) {
		table[index] = now;
	}
	else {
		now->next = table[index];
		table[index] = now;
	}

}

template<typename KeyType, typename ValueType>
void HashTable<KeyType, ValueType>::remove(const KeyType& key) {
	int index = hash(key);
	if (table[index]) {
		if (table[index]->key == key) {
			HashNode<KeyType, ValueType>* next = table[index]->next;
			delete table[index];
			table[index] = next;
		}
		else {
			HashNode<KeyType, ValueType>* current = table[index];
			while (current->next && current->next->key != key) {
				current = current -> next;
			}
			if (current->next) {
				HashNode<KeyType, ValueType>* next = current->next->next;
				delete current->next;
				current->next = next;
			}
		}
	}
}

template<typename KeyType, typename ValueType>
bool HashTable<KeyType, ValueType>::find(const KeyType& key, ValueType& value) const {
	int index = hash(key);
	if (table[index]) {
		if (table[index]->key == key) {
			value = table[index]->value;
			return true;
		}
		else {
			HashNode<KeyType, ValueType>* current = table[index];
			while (current->next && current->next->key != key) {
				current = current->next;
			}
			if (current->next) {
				value = current->next->value;
				return true;
			}
		}
	}
	return false;
}


int mian() {
	HashTable<int, char> h(10000);
	h.insert(1, 'a');
	h.insert(2, 'b');
	h.insert(3, 'c');
	h.insert(4101, 'd');

	char val;
	if (!h.find(43, val)) {
		cout << "43 not found!" << endl;
	}
	if (h.find(4101, val)) {
		cout << "4101 found,value is " << val << endl;
	}
	return 0;
}