# Key-value store

Write this file yourself, in your own words.

## The problem

(What does the program do? What goes in? What comes out?)

This program store the data using hash map data structure. Split the data to pair key and value and use hash function to decide where should data be store in the list.
Input is key and value that program will hash the key and decide the slot(bucket). Later user can use the key that had been set to get the value of that key through some method below. The reason we store data like this because it fast to pull out data with key. For example if user know what their key are or they have their key the time complexity only O(1). 


This hash map class have 4 main methods:

add: User input the key and value for that key. Then program store it into the hash map.

get: User input the key and hash class return the value of it. But only return the value and user can use to print or as value for other function.

modify/ change: User input key and modify the value of that key.

delete: User input the key and program delete that key and value.

When missing a key the program only check the bucket in the slot that hash function return and return nothing if the name is not correct.

## Examples

(Two or three examples worked by hand, with one edge case.)

Table: 10 slots, all empty at the start.
Hash function: sum of (index × ASCII code of each letter), then slot = hash % 10.

### 1. Normal case: add, then get

```
Call:     add("Sara", 1234)
Inside:   hash("Sara") = 0*83 + 1*97 + 2*114 + 3*97 = 616
          slot = 616 % 10 = 6
          bucket 6 before = [ ]
          find("Sara") in bucket 6 = false   (Sara is not there yet)
Result:   returns true
          bucket 6 after  = [ ("Sara", 1234) ]
```

```
Call:     get("Sara", output_value)          (output_value starts empty)
Inside:   hash("Sara") = 616, slot = 6
          bucket 6 = [ ("Sara", 1234) ]
          find("Sara") in bucket 6 = true
Result:   returns true
          output_value = 1234
          bucket 6 unchanged
```

### 2. Edge case: add a key that already exists

```
Call:     add("Sara", 6789)
Inside:   hash("Sara") = 616, slot = 6
          bucket 6 = [ ("Sara", 1234) ]
          find("Sara") in bucket 6 = true
Result:   returns false (nothing added; use change to replace a value)
          bucket 6 unchanged = [ ("Sara", 1234) ]
```

### 3. Edge case: get a key that does not exist

```
Call:     get("Tom", output_value)           (output_value starts empty)
Inside:   hash("Tom") = 0*84 + 1*111 + 2*109 = 329
          slot = 329 % 10 = 9
          bucket 9 = [ ]
          find("Tom") in bucket 9 = false
Result:   returns false
          output_value is not touched, so it stays empty
```


## Breakdown

(The smaller problems this splits into.)
1. create a struct Entry, Then create vector table to store a vector of Entry in main. Table is member of hash map class.
2. Create a hash fucntion that take in only the key and return the slot or bucket number that key will be store.
3. method to find the Entry by the key input. either `find` return true or false.
4. `add`  base on value of `find` to either add or refuse the new set of key-value. and return true or false.
5. `get` base on the value of `find` either return true and set a value or false and leave it empty.
6. `change` same thing with `find` either modify the value or return false and nothing happen to the value.
7. `delete` same thing return delete the key and value and return true or return false and nothing happen.
8. Initialize hash variable, read command line and fucntion call all happen in main.
## Plan

(Your approach in plain words or pseudocode.)

hash function: input the key and apply algorithm to turn it to an int and return it. In this project we used (sum index times ASCII of each letter, then modulo 10).

find: hash the key, check only that bucket, return the index or -1 (int).

get: if -1, return false; else copy the value and return true.

add: if not -1, return false; else push_back into table[slot] and return 
true.

change: if -1, return false; else set table[slot][index].value and return true.

remove (not delete, which is a C++ keyword): if -1, return false; else swap with the last entry, pop_back(), and return true.

## What I learned

+ Hash map is an array of buckets, each bucket is a list of pair (key-value) entries, and hash function pick the bucket.
+ For every methods (add, get, change, delete) the first step is the same:
+  **Hash function:** A function that read the key, follow an algorithm process the key and decides the bucket.
		+ Hash function only turns the key into a number. 
		+ Then modulo turns that number into a slot.
		+ It run inside each method. This is the first step of each method.
+ **Collision ** is when 2 or more keys landing in the same spot.
+ **Separate Chaining: **  Each slot of hash map keeps its own list of entries, so that collisions can share a slot.
+ The same key must always give the same number, or `get` look in the wrong slot. The rule(algorithm) that you set in the hash function must be the same.
+ **Time**: Usually O(1) b/c buckets stay small. Worst case O(n), when many collide into one bucket. Adding more buckets (resizing) keeps buckets small.
+ **Space**: O(n) for the entries (opposite with time), plus some empty buckets. Using extra memory to get speed is the **time-space trade-off**.
