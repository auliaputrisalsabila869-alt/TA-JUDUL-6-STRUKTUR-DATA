#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

struct Mahasiswa {
    string nim;
    string nama;
    int umur;
    Mahasiswa* next;
};

Mahasiswa* hashTable[TABLE_SIZE];

int hashFunction(string nim) {
    int sum = 0;
    for(char c : nim) {
        sum += c;
    }
    return sum % TABLE_SIZE;
}

void insertData(string nim, string nama, int umur) {
    int index = hashFunction(nim);
    Mahasiswa* newNode = new Mahasiswa{nim, nama, umur, nullptr};

    if(hashTable[index] == nullptr) {
        hashTable[index] = newNode;
    } else {
        Mahasiswa* temp = hashTable[index];
        while(temp->next != nullptr)
            temp = temp->next;
        temp->next = newNode;
    }
}

void displayTable() {
    for(int i = 0; i < TABLE_SIZE; i++) {
        cout << i << ": ";
        if(hashTable[i] == nullptr) {
            cout << "EMPTY";
        } else {
            Mahasiswa* temp = hashTable[i];
            while(temp != nullptr) {
                cout << "[" << temp->nim << ", " << temp->nama << ", " << temp->umur << "] -> ";
                temp = temp->next;
            }
            cout << "NULL";
        }
        cout << endl;
    }
}

void searchData(string nim) {
    int index = hashFunction(nim);
    Mahasiswa* temp = hashTable[index];

    while(temp != nullptr) {
        if(temp->nim == nim) {
            cout << "Data ditemukan: " << temp->nama 
                 << " (NIM: " << temp->nim << "), Umur: " << temp->umur << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Data tidak ditemukan!" << endl;
}

int main() {
    for(int i = 0; i < TABLE_SIZE; i++)
        hashTable[i] = nullptr;

    insertData("2415061023", "Salsabila", 19);
    insertData("2415061011", "Aulia", 20);
    insertData("2415061119", "Putri", 18);
    insertData("2315061008", "Caca", 21);
    insertData("2315061098", "Chelsy", 22);

    cout << "Daftar Data Mahasiswa:" << endl;
    displayTable();

    cout << endl;
    searchData("2415061023");
    searchData("2315061098");

    return 0;
}