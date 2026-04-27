#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include "Vector.h"
#include "product.h" // Includes json.hpp and string
#include <string>
using namespace std;

class FileHandler {
private:
    string filename; // Path to storage file

public:
    // constructor with a default file name
    FileHandler(const std::string& file = "products.json"); 
    
    // writes the catalog list to a JSON file
    void save(const Vector<product*>& products);
    
    // reads from file and reconstructs the specific child objects
    Vector<product*> load();
};

#endif