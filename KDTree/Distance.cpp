#include "Distance.hpp"
#include <vector>
#include <string>
#include <cstdlib>
#include <iostream>
#include <iomanip>
using namespace std;

//yperfortwsh telestwn gia ton elegxo apostashs metaksi
//tou xeiroterou dianismatos ths ouras kai tou dianismatos
//pou elegxoume
bool Distance::operator<(const Distance& other) const {
        return distance < other.distance;  
    }


//ektypwsh twn k kontinwterwn dianysmatwn
std::ostream& operator <<(std::ostream& stream, const Distance& vec) {
    stream << std::setprecision(5);
    stream << vec.distance << " [" << vec.word << "]";

    return stream;
}
