#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// creates dynamically allocated array of strings & returns a pointer to it
string* createArray(int size) {
    return new string[size];
}

// Reads names from the already-opened file into the array, in order
void populateArray(string* arrayOfNames, ifstream& fin) {
    int i = 0;
    while (fin >> arrayOfNames[i])     {
        i++;
    }
}

// Prints the index, memory address, and contents of every element
void printArray(string* arrayOfNames, int size) {
    for (int i = 0; i < size; i++)     {
        cout << i << "\t" << &arrayOfNames[i] << "\t" << arrayOfNames[i] << endl;
    }
}

// frees memory used by array
void deleteArray(string* arrayOfNames) {
    delete[] arrayOfNames;
}

// removes the first occurrence of to_remove
void removeOneName(string to_remove, string*& arrayOfNames, int& size)
{
    // find name's position, -1 stands in for not found
    int position = -1;
    int i = 0;
    while (position == -1 && i < size)
    {
        if (arrayOfNames[i] == to_remove)
        {
            position = i;
        }
        i++;
    }

    if (position == -1)
    {
        cout << to_remove << " was not found in the list (or the list is empty)." << endl;
    }
    else
    {
        string* newArray = createArray(size - 1);

        // copy everything except element at position
        int newIndex = 0;
        for (int oldIndex = 0; oldIndex < size; oldIndex++)
        {
            if (oldIndex != position)
            {
                newArray[newIndex] = arrayOfNames[oldIndex];
                newIndex++;
            }
        }

        deleteArray(arrayOfNames);
        arrayOfNames = newArray;
        size--;
    }
}

int main()
{
    ifstream fin;
    fin.open("NameList.txt");

    if (!fin.is_open())
    {
        cout << "Error: could not open NameList.txt" << endl;
        return 1;
    }

    int size = 0;
    fin >> size;

    string* names = createArray(size);
    populateArray(names, fin);
    fin.close();

    cout << "Original list:" << endl;
    printArray(names, size);

    removeOneName("Oh_Henry", names, size);

    cout << endl << "After removing Oh_Henry:" << endl;
    printArray(names, size);

    deleteArray(names);
    names = nullptr;

    return 0;
}
