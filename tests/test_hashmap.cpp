// Tests for Hash_map. This program has its own main(), so do not add it
// to the k_v_Store project in Visual Studio (one program, one main).
#include "../k_v_Store/hashmap.h"

int failed = 0;

// Every test ends here: a name, and a condition that should be true.
void check(const std::string& name, bool ok)
{
    if (ok)
    {
        std::cout << "PASS  " << name << "\n";
    }
    else
    {
        std::cout << "FAIL  " << name << "\n";
        failed++;
    }
}

void test_grow()
{
    // 1. Set up: make a new map and the data.
    Hash_map hash;
    std::string names[] = { "tom", "sara", "kay", "kim", "jim", "quay", "ben", "ali" };

    // 2. Act: add 7 keys, check, then add the 8th.
    for (int i = 0; i < 7; i++)
    {
        hash.add({ names[i], "1234" });
    }
    check("7 keys: still 10 buckets", hash.size() == 10);

    hash.add({ names[7], "1234" });

    // 3. Check: compare the real result with the expected result.
    check("8 keys: grows to 20 buckets", hash.size() == 20);
    check("8 keys: counter is 8", hash.get_counter() == 8);

    bool all_found = true;
    for (int i = 0; i < 8; i++)
    {
        std::string value;
        if (!hash.get(names[i], value) || value != "1234")
        {
            all_found = false;
        }
    }
    check("8 keys: every key is still there", all_found);
}

// Your turn: write test_remove() here.
void test_remove()
{
    // 1. Set up: make a new map and the data.
    Hash_map hash;
    int slot = 0;
    std::string names[] = { "tom", "sara", "kay", "kim", "jim", "quay", "ben", "ali" };

    // 2. Act: add 7 keys, check, then add the 8th.
    for (int i = 0; i < 8; i++)
    {
        hash.add({ names[i], "1234" });
    }
    check("8 keys: grows to 20 buckets", hash.size() == 20);
    check("8 keys: counter is 8", hash.get_counter() == 8);

    hash.remove("tom");
    check("7 keys: counter is 7", hash.get_counter() == 7);

    hash.remove("kay");
    check("6 keys: counter is 6", hash.get_counter() == 6);

    hash.remove("nobody");
    check("6 keys: counter is 6", hash.get_counter() == 6);

    check("tom is gone", hash.find("tom", slot) == -1);
    check("sara still there", hash.find("sara", slot) != -1);

    std::cout << "\n\n";
    Hash_map hash2;

    hash2.add({ "kay", "1234" });
    hash2.add({ "tom", "1234" });

    hash2.remove("kay");
    hash2.remove("nobody");
    check("remove nobody returns false", hash2.remove("nobody") == false);

    check("kay is gone", hash2.find("kay", slot) == -1);
    check("tom still there", hash2.find("tom", slot) != -1);


}
int main()
{
    test_grow();
    test_remove();

    std::cout << "\n" << failed << " test(s) failed\n";
    return failed;
}
