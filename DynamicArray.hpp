#ifndef DYNAMIC_ARRAY_HPP
#define DYNAMIC_ARRAY_HPP

#include "Patient.hpp"
#include <stdexcept>

class DynamicArray {
private:
	Patient* data;
	int capacity;
	int size;

	void resize() {
		int newCapacity = capacity * 2;
		Patient* newData = new Patient[newCapacity];

		for (int i = 0; i < size; i++) {
			newData[i] = data[i];
		}

		delete[] data;
		data = newData;
		capacity = newCapacity;
	}

public:
	DynamicArray(int initialCapacity = 10)
		: capacity(initialCapacity), size(0) {
		data = new Patient[capacity];
	}

	~DynamicArray() {
		delete[] data;
	}

	DynamicArray(const DynamicArray& other)
		: capacity(other.capacity), size(other.size) {
		data = new Patient[capacity];
		for (int i = 0; i < size; i++) {
			data[i] = other.data[i];
		}
	}

	DynamicArray& operator=(const DynamicArray& other) {
		if (this != &other) {
			delete[] data;
			capacity = other.capacity;
			size = other.size;
			data = new Patient[capacity];
			for (int i = 0; i < size; i++) {
				data[i] = other.data[i];
			}
		}
		return *this;
	}

	void pushBack(const Patient& p) {
		if (size == capacity) {
			resize();
		}
		data[size] = p;
		size++;
	}

	Patient& operator[](int index) {
		if (index < 0 || index >= size) {
			throw out_of_range("Index out of range");
		}
		return data[index];
	}

	const Patient& operator[](int index) const {
		if (index < 0 || index >= size) {
			throw out_of_range("Index out of range");
		}
		return data[index];
	}

	int getSize() const { return size; }
	int getCapacity() const { return capacity; }
	void clear() { size = 0; }

	void swapElements(int i, int j) {
		Patient temp = data[i];
		data[i] = data[j];
		data[j] = temp;
	}

	Patient* getRawPointer() { return data; }
	const Patient* getRawPointer() const { return data; }
};

#endif