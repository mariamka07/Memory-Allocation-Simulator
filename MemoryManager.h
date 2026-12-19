#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

class Block {
public:
    int start;
    int size;
    bool free;
    int processId;
    Block* next;
    Block* prev;

    Block(int s, int sz, bool f = true, int pid = -1)
        : start(s), size(sz), free(f), processId(pid), next(nullptr), prev(nullptr) {
    }
};

class MemoryManager {
private:
    Block* first;

    void splitAndAssign(Block* b, int pid, int size);

    void mergeFreeBlocks();

public:
    MemoryManager(int totalSize);
    ~MemoryManager();

    bool allocateFirstFit(int pid, int size);
    bool allocateBestFit(int pid, int size);
    bool allocateWorstFit(int pid, int size);

    bool deallocate(int pid);
    void display() const;

    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);

    const Block* getHead() const {
        return first;
    }
};
#endif
