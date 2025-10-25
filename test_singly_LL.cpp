#include <iostream>
#include <stdexcept> // for std::out_of_range
#include "linked_list.h"

template <typename T>
void try_insert(LinkedList<T> &list, const T &value, size_t index, const char *label)
{
    std::cout << "\n[TEST] " << label << " → add(" << value << ", " << index << ")\n";
    try
    {
        list.add(value, index);
        std::cout << "Inserted successfully.\n";
    }
    catch (const std::out_of_range &e)
    {
        std::cout << "Correctly threw std::out_of_range: " << e.what() << "\n";
    }
    catch (const std::exception &e)
    {
        std::cout << "Correctly threw exception: " << e.what() << "\n";
    }
    list.print();
    std::cout << "Size: " << list.size() << "\n";
}

template <typename T>
void try_remove(LinkedList<T> &list, size_t index, const char *label)
{
    std::cout << "\n[TEST] " << label << " → remove(" << index << ")\n";
    try
    {
        list.remove(index);
        std::cout << "Removed successfully.\n";
    }
    catch (const std::out_of_range &e)
    {
        std::cout << "Correctly threw std::out_of_range: " << e.what() << "\n";
    }
    catch (const std::exception &e)
    {
        std::cout << "Correctly threw exception: " << e.what() << "\n";
    }
    list.print();
    std::cout << "Size: " << list.size() << "\n";
}

template <typename T>
void check_contains(const LinkedList<T> &list, const T &value, const char *label)
{
    std::cout << "\n[TEST] " << label << " → contains(" << value << "): "
              << (list.contains(value) ? "true" : "false") << "\n";
}

int main()
{
    LinkedList<int> list;

    std::cout << "Appending 10, 20, 30...\n";
    list.append(10);
    list.append(20);
    list.append(30);
    list.print();

    std::cout << "\nPrepending 5...\n";
    list.prepend(5);
    list.print();

    // ---- Contains checks on current list ----
    check_contains(list, 5, "Contains after prepend (should be true)");
    check_contains(list, 30, "Contains tail (should be true)");
    check_contains(list, 99, "Contains missing value (should be false)");

    // ---- Insert edge cases on a non-empty list ----
    // Insert at head (index 0)
    try_insert(list, 99, 0, "Insert at head");

    // Insert at tail (index == size)
    try_insert(list, 77, list.size(), "Insert at tail");

    // Insert in the middle (pick a valid interior index)
    size_t mid_index = (list.size() > 2) ? 2 : 1;
    try_insert(list, 15, mid_index, "Insert in the middle");

    // ---- Invalid insertions (should throw) ----
    // index > size
    try_insert(list, 123, list.size() + 1, "Invalid insert (index = size+1)");

    // some large invalid index
    try_insert(list, 456, 100, "Invalid insert (index = 100)");

    // ---- Remove tests on current list ----
    // Remove head
    try_remove(list, 0, "Remove head");

    // Remove tail (index == size-1)
    if (list.size() > 0)
    {
        try_remove(list, list.size() - 1, "Remove tail");
    }

    // Remove middle element (if possible)
    if (list.size() >= 3)
    {
        try_remove(list, 1, "Remove from middle (index = 1)");
    }

    // Contains checks after removals
    check_contains(list, 99, "Contains 99 after possible removals");
    check_contains(list, 77, "Contains 77 after possible removals");
    check_contains(list, 15, "Contains 15 after possible removals");

    // ---- Invalid removals (should throw) ----
    try_remove(list, list.size(), "Invalid remove (index = size)");
    try_remove(list, 100, "Invalid remove (index = 100)");

    // ---- Clear and contains on empty ----
    std::cout << "\nClearing list...\n";
    list.clear();
    list.print();
    std::cout << "Size after clear: " << list.size() << "\n";

    check_contains(list, 10, "Contains on empty list (should be false)");

    // ---- Insert on an empty list ----
    try_insert(list, 111, 0, "Insert into empty list at index 0");
    check_contains(list, 111, "Contains 111 after insert into empty (should be true)");

    // Invalid: insert at index 2 when size is 1
    try_insert(list, 222, 2, "Invalid on small list (index 2, size 1)");

    // Remove last remaining element (head/tail same)
    try_remove(list, 0, "Remove sole element (index 0)");
    check_contains(list, 111, "Contains 111 after removing sole element (should be false)");

    // Final state
    std::cout << "\nFinal list state:\n";
    list.print();
    std::cout << "Final size: " << list.size() << "\n";

    return 0;
}
