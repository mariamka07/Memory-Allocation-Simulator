// MemoryAllocation.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <iostream>
#include "MemoryManager.h"
#include <fstream>
using namespace std;

void MemoryManager::splitAndAssign(Block* b, int pid, int size)
{
	if (b->size > size) {
		Block* rest = new Block(b->start + size, b->size - size);
		rest->next = b->next;
		rest->prev = b;
		if (b->next) b->next->prev = rest;
		b->next = rest;
	}
	b->size = size;
	b->free = false;
	b->processId = pid;
}

void MemoryManager::mergeFreeBlocks()
{
	Block* cur = first;
	while (cur && cur->next) {
		if (cur->free && cur->next->free) {
			Block* toDelete = cur->next;
			cur->size += toDelete->size;
			cur->next = toDelete->next;
			if (toDelete->next)
				toDelete->next->prev = cur;
			delete toDelete;
		}
		else {
			cur = cur->next;
		}
	}
}

MemoryManager::MemoryManager(int totalSize)
{
	first = new Block(0, totalSize);
}

MemoryManager::~MemoryManager()
{
	while (first != NULL) {
		Block* tmp = first;
		first = first->next;
		delete tmp;
	}
}

bool MemoryManager::allocateFirstFit(int pid, int size) {

	Block* cur = first;
	while (cur) {
		if (cur->free && cur->size >= size) {
			splitAndAssign(cur, pid, size);
			return true;
		}
		cur = cur->next;
	}
	return false;
}


bool MemoryManager::allocateBestFit(int pid, int size)
{
	Block* best = nullptr;
	Block* cur = first;
	while (cur) {
		if (cur->free && cur->size >= size) {
			if (best == nullptr || cur->size < best->size)
				best = cur;
		}
		cur = cur->next;
	}
	if (best == nullptr) return false;
	splitAndAssign(best, pid, size);
	return true;
}

bool MemoryManager::allocateWorstFit(int pid, int size)
{
	Block* worst = nullptr;
	Block* cur = first;
	while (cur) {
		if (cur->free && cur->size >= size) {
			if (worst == nullptr || cur->size > worst->size)
				worst = cur;
		}
		cur = cur->next;
	}
	if (worst == nullptr) return false;
	splitAndAssign(worst, pid, size);
	return true;
}

bool MemoryManager::deallocate(int pid)
{
	Block* cur = first;
	bool found = false;
	while (cur) {
		if (!cur->free && cur->processId == pid) {
			cur->free = true;
			cur->processId = -1;
			found = true;
		}
		cur = cur->next;
	}
	if (found) mergeFreeBlocks();

	return found;
}

void MemoryManager::display() const
{
	Block* cur = first;
	while (cur != NULL) {
		cout << "[" << cur->start << "-" << cur->start + cur->size - 1 << ": ";
		if (cur->free) cout << "FREE";
		else cout << "P" << cur->processId;
		cout << " (" << cur->size << ")]";
		if (cur->next) cout << " -> ";
		cur = cur->next;
	}
	cout << endl;
}

bool MemoryManager::saveToFile(const string& filename) const {
	ofstream out(filename);
	if (!out) return false;
	Block* cur = first;
	while (cur) {
		out << cur->start << " " << cur->size << " "
			<< (cur->free ? 1 : 0) << " " << cur->processId << "\n";
		cur = cur->next;
	}
	return true;
}


bool MemoryManager::loadFromFile(const string& filename) {
	ifstream in(filename);
	if (!in) return false;

	Block* newHead = nullptr;
	Block* tail = nullptr;
	int expectedStart = 0;
	int s, sz, f, pid;
	bool ok = true;

	while (in >> s >> sz >> f >> pid) {
		if (s != expectedStart || sz <= 0 || (f != 0 && f != 1)) {
			ok = false;
			break;
		}
		Block* b = new Block(s, sz, f == 1, pid);
		if (!newHead) newHead = b;
		else { tail->next = b; b->prev = tail; }
		tail = b;
		expectedStart = s + sz;
	}
	if (!in.eof()) ok = false;

	if (!ok || !newHead) {
		while (newHead) {
			Block* tmp = newHead;
			newHead = newHead->next;
			delete tmp;
		}
		return false;
	}

	while (first) {
		Block* tmp = first;
		first = first->next;
		delete tmp;
	}
	first = newHead;
	return true;
}
