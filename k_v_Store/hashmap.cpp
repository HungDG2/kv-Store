#include "hashmap.h"

Hash_map::Hash_map() : table(10) {}

int Hash_map::size()
{
	return table.size();
}

double Hash_map::get_counter()
{
	return counter;
}

void Hash_map::grow()
{
	counter = 0.0;
	std::vector<std::vector< Entry >> new_table(table.size() * 2);
	table.swap(new_table); // Now table have 20 slot and it all empty.

	for (int slot = 0; slot < new_table.size(); slot++)
	{
		if (!(new_table[slot].empty()))
		{
			for (int j = 0; j < new_table[slot].size(); j++)
			{
				add(new_table[slot][j]);
			}
		}
	}
	
}

int Hash_map::hash_func(std::string key)
{
	int result = 0;
	for (auto i = 0; i < key.size(); i++)
	{
		result += int(key[i]) * i; // convert the char to ascii number then add it to result.
	}

	return result % table.size();
}

int Hash_map::find(const std::string& key, int& slot)
{
	slot = hash_func(key);
	if (table[slot].empty())
	{
		return -1;
	}

	for (int i = 0; i < table[slot].size(); i++)
	{
		if (key == table[slot][i].key)
		{
			return i;
		}
	}
	return -1;
}

bool Hash_map::add(Entry pair)
{
	int slot = 0;

	if (find(pair.key, slot) == -1) //available
	{
		table[slot].push_back(pair);
		counter++;

		if ((counter / table.size()) >= 0.75)
		{
			grow();
		}

		return true;
	}
	return false;
}

/* RANDOM NOTE/ curious
	In a real data system. What if when data get lot of modification We need to count it and either make report.?
*/
bool Hash_map::modify(const std::string& key, const std::string& new_value)
{
	int slot = 0;
	int idx = find(key,slot);

	if (idx == -1) // key not found
	{
		return false;
	}

	table[slot][idx].value = new_value;

	return true;
}

bool Hash_map::get(const std::string& key, std::string& value)
{
	int slot = 0;
	int idx = find(key, slot);

	if (idx == -1) // not found
	{
		return false;
	}

	value = table[slot][idx].value;
	return true;
}

void Hash_map::swap_Entry(Entry& first, Entry& last)
{
	Entry Temp = first;
	first = last;
	last = Temp;
}

bool Hash_map::remove(const std::string& key)
{
	int slot = 0;
	int idx = find(key, slot);
	int bucket_size = table[slot].size();

	if (idx == -1)		// if key not in the list
	{
		return false;
	}

	if (bucket_size == 1 || (bucket_size - 1) == idx)	// this hanle case only 1 entry and the last entry in the list.
	{
		table[slot].pop_back();
		counter--;
		return true;
	}
	else		// for all other cases
	{
		swap_Entry(table[slot][idx], table[slot][bucket_size - 1]);
		table[slot].pop_back();
		counter--;
		return true;
	}
}