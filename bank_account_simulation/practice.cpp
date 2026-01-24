#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include "json.hpp"
using namespace std;
using json = nlohmann::json;

int main(){
    ifstream f("dummy.json");

    if(!f.is_open()){
        cout<<"Error in loaading file"<<endl;
        return 1;
    
    }
    json j;

    f>>j;

    
    f.close();
    cout<<"File finished"<<endl;
    return 0;
}