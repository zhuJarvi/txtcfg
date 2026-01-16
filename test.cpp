#include <iostream>
#include "txtcfg.hpp"
using namespace std;

int main() {
    

    Config cfg;
    cfg.parser("config.cfg");

    for (auto it = cfg.config.begin(); it!= cfg.config.end(); ++it) {
        std::cout << it->first << "  " << it->second[0] << std::endl;
    }
    
    cfg.set("name", std::vector<std::string>{"lily"});
    cfg.set("age", std::vector<std::string>{"25"});
    cfg.set("gender", std::vector<std::string>{"male"});

    std::vector<int> age = cfg.get<int>("age");
    std::cout << "age: " << age[0] << std::endl;

    std::vector<float> c = cfg.get<float>("c");
    for(float i : c){
        std::cout << i << " ";
    }
    return 0;

}
