/*Voithitiko struct Distance.hpp
perrisoteres plhrofories gia tis
synarthseis sto Distance.cpp*/
#include <string>
#include <vector>
using namespace std;


#ifndef _DISTANCE_HPP_
#define _DISTANCE_HPP_

struct Distance {
    double distance;
    string word;
    friend  std::ostream& operator <<(std::ostream& stream, const Distance& vec);
    bool operator < (const Distance& other) const;

};

#endif