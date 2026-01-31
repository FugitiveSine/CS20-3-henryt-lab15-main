#include "hashing.hpp"
using namespace std;

// TODO put your function definitions here

// A helper method for hashing strings:
// convert a given string into its equivalent base-10 integer
// when treated as a base-256 ASCII number
int base256conversion(const string &s) {
    // TODO
    int maxSize = s.size();
    int base = 1;
    int total = 0;
    for(int i = 0; i < maxSize; i++){
        total += (base * (s[maxSize - 1 - i]));
        base *= 256;
    }
    return total;
}


int cs20::hash(const string &key, int foldSize) {
    // TODO
    int temp = 0;
    int index = 0;
    for(int i = 0; i < key.size(); i+= foldSize){
        temp += base256conversion(key.substr(i, foldSize));
    }
    
    return temp;
}
int cs20::hash(const int &key){
    return key;
}