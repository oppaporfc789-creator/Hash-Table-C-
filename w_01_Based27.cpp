#include <iostream>
#include <string>
#define ArraySize 200
 
using namespace std;

//create hash table with size equal to 200
string HashTable[ArraySize]; 

//========================================================
// Convert character to number based on index (a=1, b=2,...,z=26, space=0)
int charToBase27(char c){
    if (c == ' ')
        return 0;
    else if (c >= 'a' && c <= 'z')
        return c - 'a' + 1;
    else if (c >= 'A' && c <= 'Z')
        return c - 'A' + 1;
    else 
        return 0; // For any other character, return 0
}  
//========================================================
// Hash function - return the index of HashTable, by calculating with word item
int HashFunction(string item){
    // HugeNumber is calculated vai Multiply by power with word item
    long long HugeNumber = 0; // Prevent overflow calculation during multiply by power

    // Loop through each character in the word and calculate the HugeNumber
    for (int i = 0; i < item.length(); i++){

        // Multiply power based on 27 value of character
        HugeNumber = HugeNumber * 27 + charToBase27(item[i]); // item[i] is the character at index i in the word
    }
    
    // Return index of HashTable 
    return HugeNumber % ArraySize; 
}
//=======================================================
// Insert word using Linear Probing - if there is a collision
void InsertHashTable(string word){

    // Get index of HashTable by calling HashFunction
    int IndexOfHashTable = HashFunction(word);

    int StartIndex = IndexOfHashTable; // Store the original index to stop searching if returned to original index

    // Linear Probing - this method moves to the next index until find an empty slot in the hash table
    while (HashTable[IndexOfHashTable] != ""){
        
        // If same word already exits in hash table, return
        if (HashTable[IndexOfHashTable] == word){
            return; // no need to insert again
        }

        // If there is a collision, move to the next index
        IndexOfHashTable = (IndexOfHashTable + 1) % ArraySize; 

        // Safeguard: Table is full entries, stop searching
        if (IndexOfHashTable == StartIndex){
            cout << string(50, '-') << endl;
            cout << "Error: Hash table is full! Cannot insert " << word << endl;
            return;
        }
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

    // logic for-loop 
    for (int i = 0; i < sizeof(words)/sizeof(words[0]); i++){
        cout << "[Actual index] of : " << words[i] << " is " << HashFunction(words[i]) << endl;
    }

    cout << string(50, '-') << endl;

    // Insert word into hash table
    for (int i = 0; i < sizeof(words)/sizeof(words[0]); i++){
        InsertHashTable(words[i]);
    }

    cout << string(50, '-') << endl;

    // Search word in hash table
    for (int i = 0; i < sizeof(words)/sizeof(words[0]); i++){
        int index = SearchInHashTable(words[i]);
        if (index != -1){
            cout << words[i] << ": is found in hash table at index : " << index << endl;
        } else {
            cout << words[i] << ": is not found in hash table : " << index << endl;
        }
    }

    cout << string(50, '-') << endl;

    // Search word not exists in hash table
    string SearchWord = "University";

    int index = SearchInHashTable(SearchWord);
    if (index != -1){
        cout << SearchWord << ": is found in hash table at index : " << index << endl;
    } else {
        cout << SearchWord << ": is not found in hash table at index : " << index << endl;
    }

    return 0;
}
