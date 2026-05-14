#include <iostream>
#include <string>
#define ArraySize 200
 
using namespace std;

//create hash table with size equal to 200
string HashTable[ArraySize]; 

//========================================================
// Hash function - return the index of HashTable, by calculating with word item
int HashFunction(string item){
    // HugeNumber is calculated vai Multiply by power with word item
    int HugeNumber = 0;
    // Convert word to number by using ASCII code of each character in the word
    // Example: "RUPP" -> 82*31^3 + 85*31^2 + 80*31^1 + 80*31^0
    // R = 82, U = 85, P = 80

    // Loop through each character in the word and calculate the HugeNumber
    for (int i = 0; i < item.length(); i++){

        // Multiply power
        HugeNumber = HugeNumber * 31 + item[i]; // item[i] is the ASCII code of the character at index i in the word
    }
    
    // Return index of HashTable 
    return HugeNumber % ArraySize; 
}
//=======================================================
// Insert word using Linear Probing - if there is a collision
void InsertHashTable(string word){

    // Get index of HashTable by calling HashFunction
    int IndexOfHashTable = HashFunction(word);

    // Linear Probing - this method moves to the next index until find an empty slot in the hash table
    while (HashTable[IndexOfHashTable] != ""){
        
        // If same word already exits in hash table, return
        if (HashTable[IndexOfHashTable] == word){
            return; // no need to insert again
        }

        // If there is a collision, move to the next index
        IndexOfHashTable = (IndexOfHashTable + 1) % ArraySize;
    }

    // Insert word to hash table
    HashTable[IndexOfHashTable] = word;

    // Print index of hash table where the word is inserted
    cout << word << " inserted at index " << IndexOfHashTable << endl;
}

//========================================================
// SearchInHashTable - search word is is have in hash table or not - true  return 1, else false return 0
int SearchInHashTable(string word){
    
    // Get index of HashTable by calling HashFunction
    int IndexOfHashTable = HashFunction(word);

    // Store the original index to stop searching if returned to original index
    int StartIndex = IndexOfHashTable; 

    // Linear Probing Search - this method moves to the next index until find the word or an empty slot in the hash table

    while (HashTable[IndexOfHashTable] != ""){

        // If same word is found in hash table
        if (HashTable[IndexOfHashTable] == word){
            return IndexOfHashTable; // word is found in hash table
        }

        // Move to the next index
        IndexOfHashTable = (IndexOfHashTable + 1) % ArraySize;

        // Stop if returned to original index
        if (IndexOfHashTable == StartIndex){
            break;
        }
    }

    return -1; // word is not found in hash table
}

//========================================================
int main (){

    // Insert word to the HashTable
    string words [] = {"PhnomPenh", "RUPP", "Rupp", "rupp"};

    cout << " Hash Table - Introduction and Linear Probing" << endl;

    // Print a line of -- 50 times
    cout << string(50, '-') << endl;

    // Print actual value index of hash table
    for (string word: words){
        cout << "[Actual index] of : " << word << " is " << HashFunction(word) << endl;
    }

    cout << string(50, '-') << endl;

    // Insert word into hash table
    for (string word: words){
        InsertHashTable(word);
    }

    cout << string(50, '-') << endl;

    // Search word in hash table
    for (string word: words){
        int index = SearchInHashTable(word);
        if (index != -1){
            cout << word << ": is found in hash table at index : " << index << endl;
        } else {
            cout << word << ": is not found in hash table : " << index << endl;
        }
    }

    cout << string(50, '-') << endl;

    // Search word not exists in hash table
    string SearchWord = "University";

    int index = SearchInHashTable(SearchWord);
    if (index != -1){
        cout << SearchWord << ": is inserted in hash table at index : " << index << endl;
    } else {
        cout << SearchWord << ": is not inserted in hash table at index : " << index << endl;
    }

    return 0;
}