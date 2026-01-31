#pragma once

#include "Dictionary.hpp"

template<typename Key, typename Val>
class UnsortedArrayDictionary: public Dictionary<Key, Val> {
private:
    // an element in a dictionary, contains a key and a value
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

    // copy the state of the argument dictionary to `this`
    void copy(const UnsortedArrayDictionary<Key, Val>&);

public:

    // constructor with the maximum size as the argument
    UnsortedArrayDictionary(int = 100);

    // copy constructor
    UnsortedArrayDictionary(const UnsortedArrayDictionary<Key, Val>&);

    // overloaded assignment operator
    UnsortedArrayDictionary<Key, Val>& operator=(
            const UnsortedArrayDictionary<Key, Val>&);

    // destructor
    virtual ~UnsortedArrayDictionary();

    // remove all records in the dictionary, resetting to the initial state
    virtual void clear() override;

    // retrieve the record that matches the argument key
    virtual Val find(const Key&) const override;

    // add the record as a key-value pair to the dictionary
    virtual void insert(const Key&, const Val&) override;

    // remove the record that matches the argument key from the dictionary
    virtual void remove(const Key&) override;

    // return the number of records in the dictionary
    virtual int size() const override;
};

template<typename Key, typename Val>
UnsortedArrayDictionary<Key, Val>::UnsortedArrayDictionary(int i) {
    buffer = new Record[i];
    maxSize = i;
    length = 0;
}

template<typename Key, typename Val>
UnsortedArrayDictionary<Key, Val>::UnsortedArrayDictionary(
        const UnsortedArrayDictionary<Key, Val> &copyObj) {
    copy(copyObj);
}

template<typename Key, typename Val>
UnsortedArrayDictionary<Key, Val>& UnsortedArrayDictionary<Key, Val>::operator=(
        const UnsortedArrayDictionary<Key, Val> &rightObj) {
    if (this != &rightObj) {
        delete[] buffer;
        copy(rightObj);
    }
    return *this;
}

template<typename Key, typename Val>
UnsortedArrayDictionary<Key, Val>::~UnsortedArrayDictionary() {
    delete[] buffer;
}

template<typename Key, typename Val>
void UnsortedArrayDictionary<Key, Val>::clear() {
    length = 0;
}

template<typename Key, typename Val>
void UnsortedArrayDictionary<Key, Val>::copy(
        const UnsortedArrayDictionary<Key, Val> &copyObj) {
    maxSize = copyObj.maxSize;
    length = copyObj.length;
    buffer = new Record[maxSize];
    for (int i = 0; i < length; i++) {
        buffer[i] = copyObj.buffer[i];
    }
}

template<typename Key, typename Val>
Val UnsortedArrayDictionary<Key, Val>::find(const Key &k) const {
    for (int i = 0; i < length; i++) {
        if (buffer[i].k == k) {
            return buffer[i].v;
        }
    }

    throw std::string("find: error, unsuccessful search, target key not found");
}

template<typename Key, typename Val>
void UnsortedArrayDictionary<Key, Val>::insert(const Key &k, const Val &v) {
    // re-use find to check if there's a duplicate key
    try {
        find(k);
        // if that did not throw an exception, we should throw one,
        // because that means the key is already here
        throw std::string("insert: error, duplicate key");
    } catch (...) {
        // if it did throw an exception, perfect:
        // do nothing and proceed with the function as normal
    }

    // Actually insert the record into the array
    buffer[length] = Record(k, v);
    length++;
}

template<typename Key, typename Val>
void UnsortedArrayDictionary<Key, Val>::remove(const Key &k) {
    // flag == true means we found and removed the record
    bool flag = false;

    for (int i = 0; i < length; i++) {
        // check if that index stores a record with the target key
        if (buffer[i].k == k) {
            // overwrite that index with the last record in the array
            // (but don't bother to do that if the last record was the one that matched)
            if (i != length - 1) {
                buffer[i] = buffer[length - 1];
            }
            length--;
            flag = true;
            break;
        }
    }

    // if we didn't find the record...
    if (!flag) {
        throw std::string(
                "remove: error, unable to find record with matching key to remove");
    }
}

template<typename Key, typename Val>
int UnsortedArrayDictionary<Key, Val>::size() const {
    return length;
}
