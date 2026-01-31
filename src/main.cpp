//#include "HashTableOpen.hpp" // Hash method
//#include "UnsortedArrayDictionary.hpp" // Sequential method
#include "USPSsim.hpp"
#include "BinaryArrayBased.hpp"

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// HASHTABLE
void testHashTable();
void testHashInsertandSize();
void testHashRemove();
void testHashFind();
void testHashClear();


// SEQUENTIAL
//void testUnsortedArrayDict(); // README only says to test HashTableOpen class

// USPS SIMULATION
void runUSPSsim(); // construct simulation

// USPS HASH
void testHashUSPS();
void testHashUSPSten();
void testHashUSPShundred();
void testHashUSPSthousand();
void testHashUSPStenThousand();
void testHashUSPShundredThousand();

// USPS SEQ
void testSeqUSPS();
void testSeqUSPSten();
void testSeqUSPShundred();
void testSeqUSPSthousand();
void testSeqUSPStenThousand();
void testSeqUSPShundredThousand();

// USPS BINARY
void testBinUSPS();
void testBinUSPSten();
void testBinUSPShundred();
void testBinUSPSthousand();
void testBinUSPStenThousand();
void testBinUSPShundredThousand();


int main(){
    // Menu to either run program or test functions
    int option = 0; // change to 0 when done
    cout << "Welcome to the program! Please enter a number." << endl;
    cout << "1) Run Tests" << endl;
    cout << "2) Run Program" << endl;
    cout << "Enter Option: ";
    cin >> option;
    cin.ignore();
    cout << endl;

    if(option == 1){ // Do Tests
        // Specify which tests
        cout << "Which tests would you like to run?" << endl;
        cout << "1) USPS Simulator Hash" << endl;
        cout << "2) USPS Simulator Sequential" << endl;
        cout << "3) USPS Simulator Binary" << endl;
        cout << "4) Hash Table " << endl;
        cout << "Enter Option: ";
        cin >> option;
        cin.ignore();
        cout << endl;

        switch(option){
            case 1:
            testHashUSPS();
            break;

            case 2:
            testSeqUSPS();
            break;
            
            case 3:
                try{
                    testBinUSPS();
                }catch(string &e){
                    cout << e << endl;
                }
            break;
            case 4:
                try{
                    testHashTable();
                }catch(string &e){
                    cout << e << endl;
                }
            break;

            default:
            cout << "Please enter a valid option." << endl;
            break;
        }
        
    }else if(option == 2){ // Run USPSsim
        runUSPSsim();

    }else{
        cout << "Please enter a valid option." << endl;
    }
    
    return 0;
}

void runUSPSsim(){
    // Ask how many objects should be processed, assign it to variable
    // Ask which kind of dictionary implementation maybe like 1) Hash, 2) Seq, 3) Binary, the create dict obj based off that 
    // Dictionary *dict ........ dict = new *whatever they chose goes here*(constructor arguments)
    // then ask if it should print all the actions (boolean)

    int numOfAddresses, dictType = 0;
    char printAsk;
    bool printBool = false;

    cout << "Welcome to the USPS Simulator!" << endl;

    cout << "How many adresses should be processed? ";
    cin >> numOfAddresses;
    cin.ignore();

    cout << "What kind of dictionary implementation do you want? 1) Hash, 2) Sequential, 3) Binary: ";
    cin >> dictType;
    cin.ignore();

    cout << "Would you like the actions to be printed? (y/n): ";
    cin >> printAsk;
    cin.ignore();

    if(printAsk == 'y' || printAsk == 'Y'){
        printBool = true;
    }else if(printAsk == 'n' || printAsk == 'N'){
        printBool = false;
    }else{
        cout << "Please enter a valid response." << endl;
    }

    USPSsim mySim(numOfAddresses, dictType, printBool);
    try{
        mySim.iterateQueue();
    }catch(string &e){
        cout << e << endl;
    }
    
}

void testBinUSPS(){
    testBinUSPSten();
    testBinUSPShundred();
    testBinUSPSthousand();
    testBinUSPStenThousand();
    testBinUSPShundredThousand();
}

void testBinUSPSten(){
    Timer myTime;
    USPSsim mySim(10, 3, false);
    myTime.start();
    mySim.iterateQueue();
    myTime.stop();
    cout << left << setw(8) << "10" 
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read() 
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}

void testBinUSPShundred(){
    Timer myTime;
    USPSsim mySim(100, 3, false);
    myTime.start();
    mySim.iterateQueue();
    myTime.stop();
    cout << left << setw(8) << "100" 
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read() 
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}
void testBinUSPSthousand(){
    Timer myTime;
    USPSsim mySim(1000, 3, false);
    myTime.start();
    mySim.iterateQueue();
    myTime.stop();
    cout << left << setw(8) << "1,000" 
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read() 
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}

void testBinUSPStenThousand(){
    Timer myTime;
    USPSsim mySim(10000, 3, false);
    myTime.start();
    mySim.iterateQueue();
    myTime.stop();
    cout << left << setw(8) << "10,000" 
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read() 
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}
void testBinUSPShundredThousand(){
    Timer myTime;
    USPSsim mySim(100000, 3, false);
    myTime.start();
    mySim.iterateQueue();
    myTime.stop();
    cout << left << setw(8) << "100,000" 
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read() 
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}

void testHashUSPS(){
    testHashUSPSten(); // 10
    testHashUSPShundred(); // 100
    testHashUSPSthousand(); // 1,000
    testHashUSPStenThousand(); // 10,000
    testHashUSPShundredThousand(); // 100,000
}

void testHashUSPSten(){
    Timer myTime;
    USPSsim mySim(10, 1, false);
    myTime.start();
    mySim.iterateQueue(); // starts processing orders from queue
    myTime.stop();
    cout << left << setw(8) << "10" 
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read() 
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}

void testHashUSPShundred(){
    Timer myTime;
    USPSsim mySim(100, 1, false);
    myTime.start();
    mySim.iterateQueue(); // starts processing orders from queue
    myTime.stop();
    cout << setw(8) << "100"
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read()
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}

void testHashUSPSthousand(){
    Timer myTime;
    USPSsim mySim(1000, 1, false);
    myTime.start();
    mySim.iterateQueue(); // starts processing orders from queue
    myTime.stop();
    cout << setw(8) << "1,000"
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read()
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}

void testHashUSPStenThousand(){
    Timer myTime;
    USPSsim mySim(10000, 1, false);
    myTime.start();
    mySim.iterateQueue(); // starts processing orders from queue
    myTime.stop();
    cout << setw(8) << "10,000"
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read()
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}

void  testHashUSPShundredThousand(){
    Timer myTime;
    USPSsim mySim(100000, 1, false);
    myTime.start();
    mySim.iterateQueue(); // starts processing orders from queue
    myTime.stop();
     cout << setw(8) << "100,000"
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read()
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}

void testSeqUSPS(){
    testSeqUSPSten();
    testSeqUSPShundred();
    testSeqUSPSthousand();
    testSeqUSPStenThousand();
    testSeqUSPShundredThousand();
}
void testSeqUSPSten(){
    Timer myTime;
    USPSsim mySim(10, 2, false);
    myTime.start();
    mySim.iterateQueue(); // starts processing orders from queue
    myTime.stop();
    cout << left << setw(8) << "10" 
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read() 
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}

void testSeqUSPShundred(){
    Timer myTime;
    USPSsim mySim(100, 2, false);
    myTime.start();
    mySim.iterateQueue(); // starts processing orders from queue
    myTime.stop();
    cout << setw(8) << "100"
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read()
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}

void testSeqUSPSthousand(){
    Timer myTime;
    USPSsim mySim(1000, 2, false);
    myTime.start();
    mySim.iterateQueue(); // starts processing orders from queue
    myTime.stop();
    cout << setw(8) << "1,000"
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read()
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}

void testSeqUSPStenThousand(){
    Timer myTime;
    USPSsim mySim(10000, 2, false);
    myTime.start();
    mySim.iterateQueue(); // starts processing orders from queue
    myTime.stop();
    cout << setw(8) << "10,000"
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read()
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}


void  testSeqUSPShundredThousand(){
    Timer myTime;
    USPSsim mySim(100000, 2, false);
    myTime.start();
    mySim.iterateQueue(); // starts processing orders from queue
    myTime.stop();
     cout << setw(8) << "100,000"
         << setw(15) << " Processes, Time(ms): " 
         << myTime.read()
         << " (" << setprecision(3) 
         << myTime.read() / 1000.0 << " seconds)" << endl;
}

void testHashTable(){
    cout << "TESTING HASH TABLE" << endl;
    cout << "==================" << endl;
    cout << endl;
    testHashInsertandSize();
    testHashRemove();
    testHashFind();
    testHashClear();
}

void testHashInsertandSize(){
    Dictionary<string, int> *d = new HashTableOpen<string, int>(10);
    string key, value;
    bool threwException = false;
    cout << "Testing Insert and Size" << endl;
    cout << "==============" << endl;

    cout << "Inserting.. (Henry, 1), (Preston 2), (Orange, 3), (Rangeo, 4) " << endl;

    cout << "Size Before: " << d->size() << endl; // nothing in dict
    d->insert("Henry", 1);
    d->insert("Preston", 2);
    d->insert("Orange", 3);
    d->insert("Rangeo", 4);
    try{
        d->insert("Rangeo", 4); // insert duplicate, throws error
    }catch(...){
        threwException = true;
    }
    
    cout << "Size After: " << d->size() << endl;
    cout << endl;
    if(threwException && d->size() == 4){
        cout << "Passed, (threw exception at duplicate, and size is correct)" << endl;
    }else{
        cout << "Failed (supposed to throw exception)" << endl;
    }
    cout << endl;
    delete d;

}
void testHashRemove(){
    Dictionary<string, int> *d = new HashTableOpen<string, int>(10);
    string key, value;
    bool threwException = false;

    cout << "Testing Remove" << endl;
    cout << "==============" << endl;
    d->insert("Henry", 1);
    d->insert("Preston", 2);
    d->insert("Orange", 3);
    d->insert("Rangeo", 4);

    cout << "Size Before: " << d->size() << endl;
    cout << "Removing.. (Rangeo, 4) " << endl;

    d->remove("Rangeo");
    cout << "Size After: " << d->size() << endl;
    cout << endl;

    // Attempt to remove Rangeo again, will throw exception
    try{
        d->remove("Rangeo");
    }catch(...){
        threwException = true;
    }

    if(threwException){
        cout << "Passed, (threw exception removing an key that wasnt found)" << endl;
    }else{
        cout << "Failed (supposed to throw exception)" << endl;
    }
    cout << endl;
    delete d;

}
void testHashFind(){
    Dictionary<string, int> *d = new HashTableOpen<string, int>(10);
    string key, value;
    bool threwException = false;
    cout << "Testing Find" << endl;
    cout << "==============" << endl;
    d->insert("Henry", 1);
    d->insert("Preston", 2);
    d->insert("Orange", 3);
    d->insert("Rangeo", 4);
    
    cout << "Finding.. (Rangeo, 4) " << endl;
    cout << "Value: " << d->find("Rangeo") << endl;

    try{
         d->find("NotInDict"); // should not find anything
    }catch(...){
        threwException = true;
    }
    cout << endl;

    if(d->find("Rangeo") == 4 && threwException){
        cout << "Passed" << endl;
    }else{
        cout << "Failed (supposed to throw exception)" << endl;
    }
    cout << endl;
    delete d;
}
void testHashClear(){
    Dictionary<string, int> *d = new HashTableOpen<string, int>(10);
    string key, value;
    cout << "Testing Clear" << endl;
    cout << "==============" << endl;

    cout << "Inserting.." << endl;
    d->insert("Henry", 1);
    d->insert("Preston", 2);
    d->insert("Orange", 3);
    d->insert("Rangeo", 4);
    cout << "Size: " << d->size() << endl;
    int totalSize = d->size();

    cout << "Clearing.." << endl;
    d->clear();
    cout << "Size After: " << d->size() << endl;
    int afterSize = d->size();
    cout << endl;

    // compare sizes from before and after the clear
    if(totalSize > afterSize){
        cout << "Passed" << endl;
    }else{
        cout << "Failed" << endl;
    }
    cout << endl;
    delete d;
}