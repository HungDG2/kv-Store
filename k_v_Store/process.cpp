#include "process.h"

std::string inputString(std::string prompt)
{
    std::string input;
    std::cout << prompt;
    std::getline(std::cin, input);
    return input;
}

void to_lower_S(std::string& s) // convert string to lower case
{
    for (auto& c : s)
    {
        c = tolower(c);
    }
}

void split(std::string& input, std::string& command, std::string& key, std::string& value)
{
    to_lower_S(input); // convert all the input befor split.

    std::istringstream in(input);

    in >> command >> key >> value;
}

Entry set_entry(const std::string& key, const std::string& value)
{
    Entry element;
    element.key = key;
    element.value = value;
    return element;
}

void print(const std::string& message)
{
    std::cout << "\n\t" << message << "\n";
}

void menu()
{
    Hash_map hash;
    Entry entry;


    do
    {
        system("cls");
        std::cout << "\n\t\t\t Simple Hash Map Key-Value Store\n";
        std::cout << "\n\t\t 1. Add an Entry to the Map.\n";
        std::cout << "\n\t\t 2. Get value of Entry using key.\n";
        std::cout << "\n\t\t 3. Change the value of the key.\n";
        std::cout << "\n\t\t 4. Delete an Entry.\n";
        std::cout << "\n\t\t 5. Get the size of the storage.\n";

        std::string input = inputString("\n\t\tEnter your text here: ");
        std::string command, key, value;
        split(input, command, key, value);



        if (command == "exit")
        {
            break;
        }

        else if (command == "size")
        {
            std::cout << "\n\t\t The size of the hash map is: " << hash.get_counter() << " \n";
            system("pause");
        }

        else if (command == "add")
        {

            if (!value.empty())
            {
                entry = set_entry(key, value);
                if (hash.add(entry))
                {
                    print("\n\t\tAdd Success.");
                }
                else {
                    print("Error, Something wrong with you pair.");
                }
            }
            else
            {
                print("Misssing value for this Key.");
            }
            system("pause");
        }

        else if (command == "find")
        {
            int slot = 0;
            int idx = hash.find(key, slot);

            if (idx == -1)
            {
                std::cout << "\n\t\t The " << key << " not found in the list\n";
            }
            else
            {
                std::cout << "\n\t\t Found it! " << key << "locate at slot " << slot << " index " << idx << "\n";
            }
            system("pause");
        }

        else if (command == "get" || command == "return")
        {
            std::string geted_value;
            if (hash.get(key, geted_value))
            {
                std::cout << "\n\t\tThe value of " << key << " is: " << geted_value << "\n";
            }
            else {
                std::cout << "\n\t\t" << key << " not found!\n";

            }
            system("pause");
        }

        else if (command == "change" || command == "modify")
        {
            //std::string new_value = inputString("Enter the new value here: ");
            if (!value.empty())
            {

                std::string getted_value;
                if (hash.modify(key, value))
                {
                    print("\n\t\tModify Success.");
                    hash.get(key, getted_value);
                    std::cout << "\n\t\tThe new value of " << key << " is: " << getted_value << "\n";
                }
                else
                {
                    print("\n\t\tError with the key.");
                }
            }
            else
            {
                print("Misssing value for this Key.");
            }
            system("pause");
        }

        else if (command == "remove" || command == "delete")
        {
            if (hash.remove(key))
            {
                print("\n\t\tSuccessful remove the Entry");
            }
            else
            {
                print("\n\t\tError with the key.");
            }
            system("pause");
        }

        else
        {
            print("Unable to read the command please try again.");
            system("pause");
        }
    } while (true);
}