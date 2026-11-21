#include <cassert>
#include <iostream>
#include <string>
#include "Table.hpp"

using namespace std;

void runTests(string name, Table::HashingFunction probe) {
    cout << "\n=== " << name << " ===\n";
    Table table(11);

    // 0, 11, and 22 all start in slot 0 (mod 11).
    assert(table.insert({0, "first"}, probe));
    assert(table.insert({11, "second"}, probe));
    assert(table.insert({22, "third"}, probe));
    table.display();

    bool found = false;
    RecordType result;
    table.find(22, found, result, probe);
    assert(found && result.value == "third");

    // Removing an item in a collision chain must not hide later items.
    assert(table.erase(11, probe));
    table.find(22, found, result, probe);
    assert(found && result.value == "third");

    // Reinsertion and updates should work.
    assert(table.insert({33, "fourth"}, probe));
    assert(table.insert({0, "updated"}, probe));
    table.find(0, found, result, probe);
    assert(found && result.value == "updated");

    table.find(99, found, result, probe);
    assert(!found);
    assert(table.size() == 3);
    cout << "Collisions and deletion: passed\n";

    // Fill all 11 slots with unique home positions: 0 through 10.
    Table fullTable(11);
    for (int key = 0; key < 11; key++) {
        assert(fullTable.insert({key, "item"}, probe));
    }
    assert(fullTable.size() == 11);
    assert(!fullTable.insert({99, "too many"}, probe));
    assert(fullTable.size() == 11);
    fullTable.find(10, found, result, probe);
    assert(found && result.key == 10);
    cout << "Full table: passed (12th different key rejected)\n";

    // A deleted slot can be used again after a full table.
    assert(fullTable.erase(5, probe));
    assert(fullTable.insert({5, "new value"}, probe));
    assert(fullTable.size() == 11);
    cout << "Reuse deleted position: passed\n";
}

int main() {
    Table simple(11);
    assert(simple.insert({300, "tractor"}));
    bool found = false;
    RecordType result;
    simple.find(300, found, result); // Default: findIndex()
    assert(found && result.value == "tractor");
    cout << "Default find(): passed\n";

    runTests("Linear probing", Table::findIndex);
    runTests("Quadratic probing", Table::quadraticProbe);
    runTests("Second hash", Table::secondHash);

    cout << "\nAll hash table tests passed!\n";
}
