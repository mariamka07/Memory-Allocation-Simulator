#include <iostream>
#include "MemoryManager.h"
using namespace std;


void runScenario(int strategy) {
    MemoryManager mem(1000);
    mem.allocateFirstFit(1, 300);
    mem.allocateFirstFit(2, 50);
    mem.allocateFirstFit(3, 100);
    mem.allocateFirstFit(4, 50);
    mem.deallocate(1);
    mem.deallocate(3);

    cout << "Before:\n";
    mem.display();

    if (strategy == 1) mem.allocateFirstFit(5, 80);
    if (strategy == 2) mem.allocateBestFit(5, 80);
    if (strategy == 3) mem.allocateWorstFit(5, 80);

    cout << "After P5(80):\n";
    mem.display();
}

void runMergeDemo() {
    MemoryManager mem(1000);
    mem.allocateFirstFit(1, 200);
    mem.allocateFirstFit(2, 300);
    mem.allocateFirstFit(3, 100);
    cout << "Before release:\n";
    mem.display();

    mem.deallocate(1);
    cout << "After P1 released:\n";
    mem.display();

    mem.deallocate(2);
    cout << "After P2 released (merged with P1's block):\n";
    mem.display();

    mem.deallocate(3);
    cout << "After P3 released (everything merges back):\n";
    mem.display();
}

void runSaveLoadDemo() {
    MemoryManager mem(1000);
    mem.allocateFirstFit(1, 200);
    mem.allocateFirstFit(2, 300);
    mem.deallocate(1);
    cout << "Memory before saving:\n";
    mem.display();

    mem.saveToFile("memory_state.txt");
    cout << "Saved to memory_state.txt\n\n";

    MemoryManager other(1000);
    if (other.loadFromFile("memory_state.txt")) {
        cout << "Loaded into a new manager:\n";
        other.display();
    }
    else {
        cout << "Load failed\n";
    }
}

int main() {
    cout << "===== FIRST FIT =====\n";   runScenario(1);
    cout << "===== BEST FIT =====\n";    runScenario(2);
    cout << "===== WORST FIT =====\n";   runScenario(3);
    cout << "===== MERGE DEMO =====\n";  runMergeDemo();
    cout << "===== SAVE / LOAD DEMO =====\n"; runSaveLoadDemo();
    return 0;
}