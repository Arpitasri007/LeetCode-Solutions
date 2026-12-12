/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
 #include <stdio.h>
#include <stdlib.h>

#define SIZE 20001

typedef struct {
    int key;
    int value;
    int used;  // flag to mark if slot is used
} Hash;

Hash hashTable[SIZE];

// Initialize hash table
void init() {
    for (int i = 0; i < SIZE; i++) {
        hashTable[i].used = 0;
    }
}

// Hash function (handles negatives)
int hashFunc(int key) {
    return (key % SIZE + SIZE) % SIZE;
}

// Insert into hash table
void insert(int key, int value) {
    int index = hashFunc(key);

    while (hashTable[index].used) {
        index = (index + 1) % SIZE;
    }

    hashTable[index].key = key;
    hashTable[index].value = value;
    hashTable[index].used = 1;
}

// Search in hash table
int search(int key) {
    int index = hashFunc(key);
    int start = index;

    while (hashTable[index].used) {
        if (hashTable[index].key == key)
            return hashTable[index].value;

        index = (index + 1) % SIZE;
        if (index == start)
            break;
    }

    return -1;
}
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    init();

    int* result = (int*)malloc(2 * sizeof(int));

    for (int i = 0; i < numsSize; i++) {
        int complement = target - nums[i];

        int index = search(complement);

        if (index != -1) {
            result[0] = index;
            result[1] = i;
            *returnSize = 2;
            return result;
        }

        insert(nums[i], i);
    }

    *returnSize = 0;
    return NULL;
}