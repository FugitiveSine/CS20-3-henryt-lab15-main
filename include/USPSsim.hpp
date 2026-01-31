#pragma once
#include "COVIDTestOrder.hpp" // includes StreetAddress.hpp
#include "HashTableOpen.hpp" // includes Dictionary.hpp hashing.hpp
#include "UnsortedArrayDictionary.hpp" // includes Dictionary.hpp
#include "BinaryArrayBased.hpp" // include Dictionary.hpp
#include "Timer.hpp"

#include <iostream>
#include <fstream>
#include <queue>
using namespace std;

class USPSsim {
    public:
    USPSsim(int numOfOrders, int dictType, bool printCout);
    ~USPSsim();

    // Reads the csv file, and creates order objects
    // Then sends the order objects to insert into dictionary
    void makeTestOrderObj();

    // Takes a order object which is coverted to a string key and int value(num of test kits)
    // Then inserts it into the dictionary
    void objectInsertion(COVIDTestOrder order, int orderNum);

    void iterateQueue();

    // Determines if the order is good to go or not
    bool checkOrder(string key, int numOfKits);

    private:
    const int MAXORDERS = 4;
    int numOfObjs;
    bool printCout;
    // Dictionary of string key and value int (num of orders)
    Dictionary<string, int> *dict;
    std::queue<COVIDTestOrder> orderQueue;
    Timer theTime;

};

// take in how many orders of objects it needs to make
// input 1 of 3 variables/enums? for which dictionary to use
// - 1) Hash, 2) Seq, 3) Binary
// a bool for cout or not
USPSsim::USPSsim(int num, int dictType, bool print){
    // detemines to cout or not (true for count, false for not)
    printCout = print;
    numOfObjs = num;

    // determines type of dictionary, then allocate memory
    if(dictType == 1){ // hash

        dict = new HashTableOpen<string, int>((numOfObjs * 2));

    }else if(dictType == 2){ // seq

        dict = new UnsortedArrayDictionary<string, int>(numOfObjs);

    }else if(dictType == 3){

        dict = new BinaryArrayBased<string, int>(numOfObjs);

    }else{
        throw std::string("Unsupported dictionary type.");
    }
    
    // read objs into queue
    makeTestOrderObj();
}

USPSsim::~USPSsim(){
    delete dict;
}


void USPSsim::makeTestOrderObj(){
    // key is street address sa and val is the num of orders from COVIDTestOrder 
    // key determined by sequential or hashing
    string key;
    int value;
    // input file to read data
    ifstream streetOrdersFile;
    streetOrdersFile.open("data/orders100k.csv");
    if(!streetOrdersFile.is_open()){
        throw std::string("Failed to open file.");
    }

    // iterate through .csv to make the objects
    for(int i = 0; i < numOfObjs; i++){
        string line;
        getline(streetOrdersFile, line);
        // use line to create object
        COVIDTestOrder obj(line);
        orderQueue.push(obj);

        //objectInsertion(obj, i);
    }
    streetOrdersFile.close();
    // once done reading start insertion process
}
// seperate loop so timer doesnt count reading then insertion
// instead we take it from a queue and not the file
void USPSsim::iterateQueue(){
    for(int i = 0; i < numOfObjs; i++){
        objectInsertion(orderQueue.front(), i);
        orderQueue.pop();
    }
}
int totalKits;
void USPSsim::objectInsertion(COVIDTestOrder order, int orderNum){
    string key, status;
    int val = order.numOrdered;
    // convert to make string
    string num = to_string(order.sa.number);
    string zip = to_string(order.sa.zip);
    string city = order.sa.city;
    string street = order.sa.street;
    key = num + zip + city + street;

    // good to insert then insert
    if(checkOrder(key, val)){
        try{
            dict->insert(key, val);
        }catch(...){ // key already exists but check order gave the go so we replace the current one with the new one
            val += dict->find(key);
            dict->remove(key);
            dict->insert(key, val);
        }
        
        status = "accepted";
    }else{ // couldnt insert (orders exceeded 4)
        status = "REJECTED";
    }
    if(printCout){
        cout << "#" << orderNum+1 << " " << status << " " << val << " Kits to" << " Address: " << num << " " << street << ", " << city << " " <<  zip << " (total " << totalKits << ")" << endl;
    }
    
}


bool USPSsim::checkOrder(string key, int numOfKits){
    totalKits = 0;
    // If key already exists it will add it to totalKits
    // If key does not exist, sets the totalKits
    try{
        totalKits = dict->find(key) + numOfKits;
    }catch(...){
        totalKits = numOfKits;
    }

    
    if(totalKits <= MAXORDERS){
        return true;
    }else{
        return false;
    }
}