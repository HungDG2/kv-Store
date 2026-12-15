#pragma once
#include <iostream>
#include <vector>
#include <string>


struct Entry
{
    std::string key;
    std::string value;
};

class Hash_map
{
private:
    std::vector<std::vector<Entry>> table;
    double counter = 0.0;
public:
    // constructor
    Hash_map();

    // This return the size (bucket or number of slot) that table have.
    int size();

    // This function take in the string
    // Use modulo to turn the string into slot number in range table size.
    int hash_func(std::string key);

    void swap_Entry(Entry& first, Entry& last);

    // Increase the size of table to double. double the size
    void grow();

    //pre condition: This function input string. then call hash funtion to get the slot number
    //post condition: Go to that slot and then loop through the list (if need) then return the index or -1 if not found.
    int find(const std::string& key, int& slot);

    // pre condition: add take pair of key and value. then hash key -> go to the slot check if exist or not
    // post condition: if not in the list -> add use push_back to the list. and return true if not return false.
    bool add(Entry pair);

    // pre condition: This function input string key -> use hash function to find the slot.
    // post condition: Go to that slot find the name match key and then change the value. Finally return true if key match and false if not.
    bool modify(const std::string& key, const std::string& new_value);

    //pre condition: This function input a constant string key and string value to set it back.
    //post condition: hash the key -> find the index  if index is -1 mean not found return false. else get the value of the key and return true
    bool get(const std::string& key, std::string& value);

    bool remove(const std::string& key);

    double get_counter();
};