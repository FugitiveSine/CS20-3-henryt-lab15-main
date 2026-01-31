#pragma once

#include "Dictionary.hpp"
#include "hashing.hpp"

template<typename Key, typename Val>
class HashTableOpen: public Dictionary<Key, Val> {
protected:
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

    // a node for the (head of a) linked list at each slot of the hash table
    struct Node {
        Record r;
        Node *next;

        Node(Record record = Record(), Node *node = nullptr) :
                r(record), next(node) {
        }
    };

    // the size of the hash table (total number of slots)
    int M;

    // the underlying (dynamic) array of (dynamic) linked lists
    Node **ht;

public:
    // default constructor
    HashTableOpen(int = 100);

    // destructor
    virtual ~HashTableOpen();

    // XXX it would be good practice to have a copy constructor and assignment operator,
    // but we'll skip those for this lab.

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
HashTableOpen<Key, Val>::HashTableOpen(int maxSize) {
    // TODO
    M = maxSize;
    ht = new Node*[M];

    for(int i = 0; i < M; i++){
        ht[i] = nullptr;
    }
}

template<typename Key, typename Val>
HashTableOpen<Key, Val>::~HashTableOpen() {
    // TODO
    clear();
    delete [] ht;
}

template<typename Key, typename Val>
void HashTableOpen<Key, Val>::clear() {
    // TODO
    // if nothing in hash table, no need to clear
    if(size() == 0){
        return;
    }
    //for each value in the array iterate through the LL to delete every node
    for(int i = 0; i < M; i++){
        Node* curr = ht[i];
        
        // checks if the spot in the array is occupied
        while(curr != nullptr){
            Node* nextNode = curr->next;
    
            delete curr;
            // then move curr to next
            curr = nextNode;
        }
        // set head to null, after deletion
        ht[i] = nullptr;
    }

}

template<typename Key, typename Val>
Val HashTableOpen<Key, Val>::find(const Key &k) const {
    // TODO
    int myHash = cs20::hash(k) % M;

    Node* curr = ht[myHash];

    // At the hash position iterate through LL until end of list is reached
    while(curr != nullptr){
        if(curr->r.k == k){ // check if key found
            return curr->r.v;
        }
        curr = curr->next;
    }
    throw std::string("Key not found.");
        
}

template<typename Key, typename Val>
void HashTableOpen<Key, Val>::insert(const Key &k, const Val &v) {
    // TODO
    int myHash = cs20::hash(k) % M;

    // check if key already exists
    Node* curr = ht[myHash];
    while (curr != nullptr) {
        if (curr->r.k == k) {
            throw std::string("insert() Error: Key already exists.");
        }
        curr = curr->next;
    }

    Node* new_node = new Node(Record(k, v));

    // ht[myHash] acts like head
    // insert new node as head each time so we dont have to traverse to end each time to insert
    new_node->next = ht[myHash];
    ht[myHash] = new_node;
}

template<typename Key, typename Val>
void HashTableOpen<Key, Val>::remove(const Key &k) {
    // TODO
    int myHash = cs20::hash(k) % M;
    if(ht[myHash] == nullptr){
        throw std::string("remove() Error: nothing to remove.");
    }

    Node* curr = ht[myHash];

    // if deletion is head, else...
    if(curr->r.k == k){
        if(ht[myHash]->next == nullptr){
            ht[myHash] = nullptr;
        }else{
            ht[myHash] = ht[myHash]->next;
        }
    }else{
        Node* prev = curr;
        curr = curr->next;
        while(curr != nullptr && curr->r.k != k){
            // sets prev right behind curr
            prev = curr;
            curr = curr->next;
        }

        if(curr == nullptr){
        throw std::string("remove() error: curr is nullptr.");
        }
        
        prev->next = curr->next;
        delete curr;
        curr = nullptr;
    }
    
}

template<typename Key, typename Val>
int HashTableOpen<Key, Val>::size() const {
    // TODO
    int counter = 0;
    for(int i = 0; i < M; i++){
        // changes curr to each array index
        Node* curr = ht[i];
        
        // then check each linked list for nodes
        while(curr != nullptr){
            counter++;
            curr = curr->next;
        }
    }
    return counter;
}
