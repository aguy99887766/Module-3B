#include <iostream>
#include <vector>
#include <functional>
#include <stdexcept>

struct HashNode {
	int key;
	bool isOccupied;
	HashNode() : key(-1), isOccupied(false) {}
	HashNode(int k) : key(k), isOccupied(true) {}
};

class hashT {

private:
	
	std::vector<HashNode> table;
	int size;

	int hash1(int key) {
		return key % size;
	}
	int hash2(int key) {
		return (key * 3 + 5) % size;	
	}

	int hash3(int key) {
		return (key * key) % size;
	}
public:

	hashT(int size) : size(size) {
		table.resize(size);
	}

	~hashT() {

	}

	void insert(int key) {
		int index = hash1(key);
		int originalIndex = index;

		while (table[index].isOccupied) {
			index = (index + 1) % size;

			if (index == originalIndex) {
				std::cout << "Table is full" << std::endl;
				return;
			}

		}
		table[index] = HashNode(key);
	}

	bool search(int key) {


		int index = hash1(key);
		int originalIndex = index;

		while (table[index].isOccupied) {
			if (table[index].key == key) {
				return true;
			}
			index = (index + 1) % size;
			if (index == originalIndex) {
				break;
			}
		}

		return false;
	}

	bool isItemEqual(int key1, int key2) {
		return key1 == key2;
	}

	int retrieve(int key) {

		int index = hash1(key);
		int originalIndex = index;

		while (table[index].isOccupied) {
			if (table[index].key == key) {

				return table[index].key;

			}
			index = (index + 1) % size;
			if (index == originalIndex) {
				break;
			}
		}
		throw std::runtime_error("Item not found");
	}

	void remove(int key) {
		int index = hash1(key);
		int originalIndex = index;
		while (table[index].isOccupied) {
			if (table[index].key == key) {
				table[index].isOccupied = false;
				std::cout << "Removed key " << key << std::endl;
				index = (index + 1) % size;
				while (table[index].isOccupied) {
					int rehashKey = table[index].key;
					table[index].isOccupied = false;
					insert(rehashKey); 
					index = (index + 1) % size;
				}
				return;
			}
			index = (index + 1) % size;
			if (index == originalIndex) {
				break;
			}
		}	
		std::cout << "Item " << key << "not found" << std::endl;
	}

	void print() {
		for (int i = 0; i<size; i++) {
			if (table[i].isOccupied) {
				std::cout << "index " << i << ": " << table[i].key << std::endl;
			} else {
				std:: cout << "index " << i << ": Empty" << std::endl;
			}
		}
	}
};

int main() {
	hashT table(10);
	table.insert(40);
	table.insert(30);
	table.insert(20);

	std::cout << "Test #1: Inserting" << std::endl;
	table.print();


	std::cout << "Test #2: Filling" << std::endl;
	table.insert(20);
	table.insert(70);
	table.insert(90);
	table.insert(10);
	table.insert(1000);
	table.insert(232);
	table.insert(111);
	table.insert(33);
	table.print();
	std::cout << "Test #3: Removal" << std::endl;

	table.remove(40);
	table.remove(30);
	table.remove(20);

	table.print();


	return 0;

}
