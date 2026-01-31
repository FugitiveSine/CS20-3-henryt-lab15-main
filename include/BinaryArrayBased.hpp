#pragma once
#include "Dictionary.hpp"

template<typename Key, typename Val>
class BinaryArrayBased: public Dictionary<Key, Val>{
private:
    struct Record {
        Key k;
        Val v;

        Record() :
            k(Key()), v(Val()) {
        }
        Record(Key x, Val y) :
            k(x), v(y) {
        }
    };

    // the underlying array-based list
    Record *buffer;
    int maxSize;
    int length;

    void copy(const BinaryArrayBased<Key, Val>&);


public:
    BinaryArrayBased(int = 100);
    BinaryArrayBased(const BinaryArrayBased<Key, Val>&);

    ~BinaryArrayBased();

    virtual void clear() override;

    // Find should utilize binary search methods
    virtual Val find(const Key&) const override;

    // Every insert should be at sorted location
    virtual void insert(const Key&, const Val&) override;

    virtual void remove(const Key&) override;

    virtual int size() const override;

    BinaryArrayBased<Key, Val>& operator=(
            const BinaryArrayBased<Key, Val>&);
};

template<typename Key, typename Val>
BinaryArrayBased<Key, Val>::BinaryArrayBased(int i){
    buffer = new Record[i];
    maxSize = i;
    length = 0;
}

template<typename Key, typename Val>
BinaryArrayBased<Key, Val>::BinaryArrayBased(
        const BinaryArrayBased<Key, Val> &copyObj) {
    copy(copyObj);
}


template<typename Key, typename Val>
BinaryArrayBased<Key, Val>::~BinaryArrayBased(){
    delete [] buffer;
}

template<typename Key, typename Val>
BinaryArrayBased<Key, Val>& BinaryArrayBased<Key, Val>::operator=(
        const BinaryArrayBased<Key, Val> &rightObj) {
    if (this != &rightObj) {
        delete[] buffer;
        copy(rightObj);
    }
    return *this;
}

template<typename Key, typename Val>
void BinaryArrayBased<Key, Val>::copy(
        const BinaryArrayBased<Key, Val> &copyObj) {
    maxSize = copyObj.maxSize;
    length = copyObj.length;
    buffer = new Record[maxSize];
    for (int i = 0; i < length; i++) {
        buffer[i] = copyObj.buffer[i];
    }
}

template<typename Key, typename Val>
void BinaryArrayBased<Key, Val>::clear(){
    for(int i = 0; i < length; i++){
        buffer[i] = Record();
    }
    length = 0;
}

template<typename Key, typename Val>
Val BinaryArrayBased<Key, Val>::find(const Key &key)const{
    int left = 0;
    int right = length-1; // might need to change to maxSize
    int middle = (left+right)/2;

    // Should always be true unless key is not found
    while(left <= right){
        middle = (left+right)/2;
        // If middle is equal to key, then element found so return it
        if(buffer[middle].k == key){
            return buffer[middle].v;
        }else if(buffer[middle].k < key){ // If middle is < key
            left = middle+1;
            
        }else if(buffer[middle].k > key){ // If middle is > key
            right = middle-1;
        }
    }
    throw std::string("Key not found.");
}

// Implement a way to insert that sorts the keys
template<typename Key, typename Val>
void BinaryArrayBased<Key, Val>::insert(const Key &key, const Val &val){
    if(length == maxSize){
        throw std::string("No more room for insertion.");
    }

    // use binary search to find correct insertion position
    int left = 0;
    int right = length-1; // might need to change to maxSize
    int middle = (left+right)/2;
    int pos = length;

    // Should always be true unless key is not found
    while(left <= right){
        // If middle is equal to key, then element found so return it
        middle = (left+right)/2;
        if(buffer[middle].k == key){
            pos = middle;
            break;
        }else if(buffer[middle].k < key){ // If middle is < key
            left = middle+1;
            pos = left;
        }else if(buffer[middle].k > key){ // If middle is > key
            right = middle-1;
            pos = middle;
        }
    }

    // move elements over, to make space
    for(int i = length; i > pos; i--){
        buffer[i] = buffer[i-1];
    }
    buffer[pos].k = key;
    buffer[pos].v = val;
    length++;
    
}

template<typename Key, typename Val>
void BinaryArrayBased<Key, Val>::remove(const Key &key){

    int left = 0;
    int right = length-1; // might need to change to maxSize
    int middle = (left+right)/2;
    int pos = length;
    bool flag = false;
    
    // Binary search for the position
    while(left <= right){
        // If middle is equal to key, then element found so return it
        middle = (left+right)/2;
        if(buffer[middle].k == key){
            pos = middle;
            flag = true;
            break;
        }else if(buffer[middle].k < key){ // If middle is < key
            left = middle+1;
            pos = left;
        }else if(buffer[middle].k > key){ // If middle is > key
            right = middle-1;
            pos = middle;
        }
    }

    
    for(int j = pos; j < length - 1; j++){
        buffer[j] = buffer[j+1];
    }
    length--;
           

    // if record not found
    if (!flag) {
        throw std::string(
                "remove: error, unable to find record with matching key to remove");
    }

}

template<typename Key, typename Val>
int BinaryArrayBased<Key, Val>::size() const{
    return length;
}