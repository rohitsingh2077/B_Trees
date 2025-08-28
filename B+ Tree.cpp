#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>
//#include <filesystem>
#include "B+ Tree.h"

#define _CRT_SECURE_NO_DEPRECATE  //for VS 2019

void insertionMethod(BPTree** bPTree) {
    int rollNo;
    int age, marks;
    string name;

    cout << "Please provide the rollNo: ";
    cin >> rollNo;

    cout << "\nWhat's the Name, Age and Marks acquired?: ";
    cin >> name >> age >> marks;

    string fileName = "DBFiles/";
    fileName += to_string(rollNo) + ".txt";
    FILE* filePtr = fopen(fileName.c_str(), "w");
    string userTuple = name + " " + to_string(age) + " " + to_string(marks) + "\n";
    fprintf(filePtr, userTuple.c_str());
    //fclose(filePtr);

    (*bPTree)->insert(rollNo, filePtr);
    fclose(filePtr);
    cout << "Insertion of roll No: " << rollNo << " Successful"<<endl;
}

void searchMethod(BPTree* bPTree) {
    int rollNo;
    cout << "what roll no do you want to search ?  ";
    cin >> rollNo;

    bPTree->search(rollNo);
}

void printMethod(BPTree* bPTree) {
    int opt;
    cout << "Press \n\t1.Hierarical-Display \n\t2.Sequential-Display\n";
    cin >> opt;

    cout << "\nHere is your File Structure" << endl;
    if (opt == 1)
        bPTree->display(bPTree->getRoot());
    else
        bPTree->seqDisplay(bPTree->getRoot());
}

void deleteMethod(BPTree* bPTree) {
    cout << "Showing you the Tree, Choose a key from here: " << endl;
    bPTree->display(bPTree->getRoot());
 
    int tmp;
    cout << "Enter a key to delete: " << endl;
    cin >> tmp;
    bPTree->removeKey(tmp);

    //Displaying
    bPTree->display(bPTree->getRoot());
}

int main() {
    cout << "\n========================================\n";
    cout << "   🚀 Welcome to the SUPER COOL DB SERVER 🚀\n";
    cout << "========================================\n\n";
    
    cout << "👋 Namaste! (नमस्ते)\n";
    cout << "🤖 I'm your friendly B+ Tree powered database buddy.\n";
    cout << "📚 Store students, search them, print them... even kick them out (delete 😉).\n";
    cout << "\nRemember: With great power comes great… SEGMENTATION FAULT if you mess up! 😂\n\n";

    int maxChildInt = 4, maxNodeLeaf = 3;
    cout << "🔧 Let's configure your database tree:\n";
    cout << "👉 Enter maximum children Internal Nodes can have (default 4): ";
    cin >> maxChildInt;
    cout << "👉 Enter maximum keys Leaf Nodes can have (default 3): ";
    cin >> maxNodeLeaf;

    BPTree* bPTree = new BPTree(maxChildInt, maxNodeLeaf);

    bool flag = true;
    int option;
    do {
        cout << "\n========================================\n";
        cout << "   DATABASE MENU (Pick your poison) \n";
        cout << "========================================\n";
        cout << "1  Insert a Student (aka add new gossip)\n";
        cout << "2  Search a Student (are they hiding?)\n";
        cout << "3 Print Tree (hierarchy OR gossip list)\n";
        cout << "4  Delete Student (oops, expelled!)\n";
        cout << "5  Exit (rage quit)\n";
        cout << "Your choice: ";
        cin >> option;

        switch (option) {
            case 1:
                cout << "\nTime to add a fresh student record!\n";
                insertionMethod(&bPTree);
                break;
            case 2:
                cout << "\n Let's play detective... who are we searching for?\n";
                searchMethod(bPTree);
                break;
            case 3:
                cout << "\n🌳 Behold, the mighty B+ Tree structure!\n";
                printMethod(bPTree);
                break;
            case 4:
                cout << "\n Danger zone! About to delete someone...\n";
                deleteMethod(bPTree);
                cout << "Well, that escalated quickly.\n";
                break;
            case 5:
                cout << "\n Bye bye! Database is going to sleep...\n";
                cout << " Remember: even databases need rest, unlike your professors! \n";
                flag = false;
                break;
            default:
                cout << "\n Invalid choice! Did you fat-finger that?\n";
                break;
        }
    } while (flag);

    return 0;
}
