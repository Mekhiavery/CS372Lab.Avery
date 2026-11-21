#pragma once

#include <cstddef>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// A record has a key and some information connected to that key.
struct RecordType {
    int key = 0;
    std::string value;
};

class Table {
public:
    // This matches the callback type shown in the assignment.
    // The size_t parameter is used to pass the search information.
    using HashingFunction = std::function<void(int, bool&, std::size_t)>;

private:
    enum class State { Empty, Used, Deleted };

    struct Slot {
        RecordType record;
        State state = State::Empty;
    };

    std::vector<Slot> slots;
    std::size_t count = 0;

    enum class Method { Linear, Quadratic, DoubleHash };

    // The probing functions need access to this table's slots.
    // SearchInfo lets the callbacks work with the correct table.
    struct SearchInfo {
        Table* table;
        std::size_t position = 0;
        bool hasSpace = false;
    };

    static std::size_t positiveMod(int number, std::size_t divisor) {
        long long answer = static_cast<long long>(number) %
                           static_cast<long long>(divisor);
        if (answer < 0) {
            answer += static_cast<long long>(divisor);
        }
        return static_cast<std::size_t>(answer);
    }

    static std::size_t getPosition(int key, std::size_t attempt,
                                   std::size_t capacity, Method method) {
        const std::size_t home = positiveMod(key, capacity);
        std::size_t jump = attempt;

        if (method == Method::Quadratic) {
            jump = (attempt * attempt) % capacity;
        }
        else if (method == Method::DoubleHash) {
            // The assignment specifically uses h2(x) = 7 - (x mod 7).
            const std::size_t step = 7 - positiveMod(key, 7);
            jump = (attempt * step) % capacity;
        }

        return (home + jump) % capacity;
    }

    // Search for a matching key, or find a slot for a new record.
    static void search(int key, bool& found, std::size_t context,
                       Method method) {
        SearchInfo* info = reinterpret_cast<SearchInfo*>(context);
        Table& currentTable = *info->table;
        const std::size_t capacity = currentTable.slots.size();
        const std::size_t noPosition = capacity;
        std::size_t firstDeleted = noPosition;

        found = false;
        info->hasSpace = false;

        // Stop after at most one table-size worth of probes.
        for (std::size_t attempt = 0; attempt < capacity; attempt++) {
            const std::size_t position =
                getPosition(key, attempt, capacity, method);
            const Slot& slot = currentTable.slots[position];

            if (slot.state == State::Used) {
                if (slot.record.key == key) {
                    found = true;
                    info->position = position;
                    return;
                }
            }
            else if (slot.state == State::Deleted) {
                if (firstDeleted == noPosition) {
                    firstDeleted = position;
                }
            }
            else { // An empty slot means this key is not present.
                info->position = (firstDeleted != noPosition)
                                    ? firstDeleted : position;
                info->hasSpace = true;
                return;
            }
        }

        // The sequence may not visit every slot with quadratic probing.
        if (firstDeleted != noPosition) {
            info->position = firstDeleted;
            info->hasSpace = true;
        }
    }

public:
    explicit Table(std::size_t capacity = 11) : slots(capacity) {
        if (capacity == 0) {
            throw std::invalid_argument("Table capacity must be positive");
        }
    }

    // Each callback has the exact signature shown in the assignment.
    static void findIndex(int key, bool& found, std::size_t context) {
        search(key, found, context, Method::Linear);
    }

    static void quadraticProbe(int key, bool& found, std::size_t context) {
        search(key, found, context, Method::Quadratic);
    }

    static void secondHash(int key, bool& found, std::size_t context) {
        search(key, found, context, Method::DoubleHash);
    }

    void find(int key, bool& found, RecordType& result,
              HashingFunction hashingFunction = findIndex) {
        SearchInfo info{ this };
        // The size_t value holds an address during this one search.
        hashingFunction(key, found, reinterpret_cast<std::size_t>(&info));
        if (found) {
            result = slots[info.position].record;
        }
    }

    // Returns false when the probe sequence cannot find an open slot.
    bool insert(const RecordType& record,
                HashingFunction hashingFunction = findIndex) {
        SearchInfo info{ this };
        bool found = false;
        hashingFunction(record.key, found,
                        reinterpret_cast<std::size_t>(&info));

        if (found) { // An existing key gets its value updated.
            slots[info.position].record = record;
            return true;
        }
        if (!info.hasSpace) {
            return false;
        }

        slots[info.position].record = record;
        slots[info.position].state = State::Used;
        count++;
        return true;
    }

    bool erase(int key, HashingFunction hashingFunction = findIndex) {
        SearchInfo info{ this };
        bool found = false;
        hashingFunction(key, found, reinterpret_cast<std::size_t>(&info));
        if (!found) {
            return false;
        }
        // Mark deleted rather than empty so later colliding keys are findable.
        slots[info.position].state = State::Deleted;
        count--;
        return true;
    }

    std::size_t size() const { return count; }
    std::size_t capacity() const { return slots.size(); }
    bool empty() const { return count == 0; }

    void clear() {
        for (Slot& slot : slots) {
            slot = Slot{};
        }
        count = 0;
    }

    void display() const {
        for (std::size_t i = 0; i < slots.size(); i++) {
            std::cout << i << ": ";
            if (slots[i].state == State::Used) {
                std::cout << slots[i].record.key;
            }
            else if (slots[i].state == State::Deleted) {
                std::cout << "deleted";
            }
            else {
                std::cout << "empty";
            }
            std::cout << '\n';
        }
    }
};
